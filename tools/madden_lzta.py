#!/usr/bin/env python3
"""Madden Football 64 type-1 LZ ("lzta") codec: decoder plus a recipe-free encoder.

Stream format: header ``01 00 00 10 00``; control ``0x80|n`` + ``n`` literal bytes;
control ``n`` (1..127) + little-endian u16 backward distance; ``00`` terminator.

The encoder reconstructs the original compressor exactly
(see docs/lzta_reconstruction.md): an Okumura LZSS binary search tree
(single root, 64 KiB ring, lookahead 127, replace on full match, best
updated only on strictly longer), greedy longest match with minimum length 3,
window 65535, serialized with the retail 4096-byte stored-page literal rule
(``serialize_paged``).  The model reproduces all 961 main-archive streams and
all four trailing-archive streams byte-for-byte from expanded payloads alone.

Hook points:
  * ``match_finder``: factory ``f(payload) -> obj`` where ``obj.search(pos)``
    inserts ``pos`` and returns ``(length, distance)`` (length 0 if none), and
    ``obj.skip(pos)`` inserts ``pos`` inside a copy.  Calls are strictly in
    increasing position order, every position exactly once.
  * ``literal_policy``: ``f(payload, start, length, next_copy) -> list[int]``
    splitting a maximal literal run into control lengths (0..127; 0 = no-op
    ``0x80``).  ``next_copy`` is ``(length, distance)`` of the following copy or
    ``None`` at end of stream.  Must sum to ``length``.
The default (both ``None``) uses a C core compiled on demand via ctypes, with a
pure-Python fallback producing identical output.
"""

from __future__ import annotations

import ctypes
import os
import shlex
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

HEADER = b"\x01\x00\x00\x10\x00"
N = 65536          # ring size
F = 127            # lookahead / max copy length
MIN_COPY = 3
WINDOW = 65535     # max distance
NIL = N
_C_SOURCE = Path(__file__).resolve().parent / "madden_lzta_core.c"
ROOT = N + 1      # single sentinel root; the whole window is one tree


class LztaError(ValueError):
    pass


# ---------------------------------------------------------------- decoder
def decode(stored: bytes, max_output: int = 16 << 20) -> bytes:
    if not stored.startswith(HEADER):
        raise LztaError("missing type-1 LZ header")
    pos, out = len(HEADER), bytearray()
    while pos < len(stored):
        control = stored[pos]
        pos += 1
        if not control:
            return bytes(out)
        count = control & 0x7F
        if len(out) + count > max_output:
            raise LztaError("output exceeds limit")
        if control & 0x80:
            if pos + count > len(stored):
                raise LztaError("truncated literal")
            out += stored[pos:pos + count]
            pos += count
        else:
            if pos + 2 > len(stored):
                raise LztaError("truncated copy")
            distance = stored[pos] | stored[pos + 1] << 8
            pos += 2
            if not 0 < distance <= len(out):
                raise LztaError("invalid copy distance")
            for _ in range(count):
                out.append(out[-distance])
    raise LztaError("unterminated type-1 LZ stream")


def recipe_of(stored: bytes) -> bytes:
    """Control bytes + copy distances (literal bytes omitted), as in the manifest."""
    if not stored.startswith(HEADER):
        raise LztaError("missing type-1 LZ header")
    pos, recipe = len(HEADER), bytearray()
    expanded = 0
    while pos < len(stored):
        control = stored[pos]
        pos += 1
        recipe.append(control)
        if not control:
            return bytes(recipe)
        count = control & 0x7F
        if control & 0x80:
            if pos + count > len(stored):
                raise LztaError("truncated literal")
            pos += count
        else:
            if pos + 2 > len(stored):
                raise LztaError("truncated copy")
            distance = stored[pos] | stored[pos + 1] << 8
            if not 0 < distance <= expanded:
                raise LztaError("invalid copy distance")
            recipe += stored[pos:pos + 2]
            pos += 2
        expanded += count
    raise LztaError("unterminated type-1 LZ stream")


# ---------------------------------------------------------------- match finders
class TreeMatchFinder:
    """Okumura-style binary search tree with ONE sentinel root (pure Python).

    Retail-exact model (docs/lzta_campaign/lanes/L30.md): unlike Okumura's
    LZSS.C (256 roots keyed by the first byte), every window position lives in a
    single tree and comparisons start at byte 0.  Before any deletion both
    layouts select identical matches; after the 64 KiB ring wraps, predecessor
    deletion reshapes the single tree differently, which is what decides the
    retail equal-length tie distances.
    """

    def __init__(self, data: bytes):
        self.data = data
        self.left = [NIL] * (N + 257)
        self.right = [NIL] * (N + 257)
        self.parent = [NIL] * (N + 257)
        self.absolute = [-1] * N

    def _delete(self, absolute: int) -> None:
        left, right, parent = self.left, self.right, self.parent
        node = absolute % N
        if self.absolute[node] != absolute or parent[node] == NIL:
            return
        if right[node] == NIL:
            r = left[node]
        elif left[node] == NIL:
            r = right[node]
        else:
            r = left[node]
            if right[r] != NIL:
                while right[r] != NIL:
                    r = right[r]
                right[parent[r]] = left[r]
                if left[r] != NIL:
                    parent[left[r]] = parent[r]
                left[r] = left[node]
                parent[left[node]] = r
            right[r] = right[node]
            parent[right[node]] = r
        if r != NIL:
            parent[r] = parent[node]
        if right[parent[node]] == node:
            right[parent[node]] = r
        else:
            left[parent[node]] = r
        parent[node] = NIL

    def _insert(self, absolute: int) -> tuple[int, int]:
        data, left, right, parent = self.data, self.left, self.right, self.parent
        node = absolute % N
        self.absolute[node] = absolute
        left[node] = right[node] = NIL
        best_length, best_position, comparison = 0, -1, 1
        candidate = ROOT
        limit = min(F, len(data) - absolute)
        while True:
            if comparison >= 0:
                if right[candidate] != NIL:
                    candidate = right[candidate]
                else:
                    right[candidate] = node
                    parent[node] = candidate
                    return best_length, best_position
            else:
                if left[candidate] != NIL:
                    candidate = left[candidate]
                else:
                    left[candidate] = node
                    parent[node] = candidate
                    return best_length, best_position
            source = self.absolute[candidate]
            length = 0
            while length < limit and data[absolute + length] == data[source + length]:
                length += 1
            if length > best_length:
                best_length, best_position = length, source
            if length >= limit:
                parent[node] = parent[candidate]
                left[node] = left[candidate]
                right[node] = right[candidate]
                if left[candidate] != NIL:
                    parent[left[candidate]] = node
                if right[candidate] != NIL:
                    parent[right[candidate]] = node
                if right[parent[candidate]] == candidate:
                    right[parent[candidate]] = node
                else:
                    left[parent[candidate]] = node
                parent[candidate] = NIL
                return best_length, best_position
            comparison = data[absolute + length] - data[source + length]

    def search(self, pos: int) -> tuple[int, int]:
        if pos >= N:
            self._delete(pos - N)
        length, source = self._insert(pos)
        return (length, pos - source) if length else (0, 0)

    skip = search


def literal_runs_127(payload: bytes, start: int, length: int, next_copy) -> list[int]:
    """Default literal policy: flush every 127 bytes."""
    chunks = [F] * (length // F)
    if length % F:
        chunks.append(length % F)
    return chunks


# ---------------------------------------------------------------- C core
_lib = None
_lib_tried = False
_c_build_dir = None


def _load_c():
    global _lib, _lib_tried, _c_build_dir
    if _lib_tried:
        return _lib
    _lib_tried = True
    if os.environ.get("MADDEN_LZTA_NO_C"):
        return None
    try:
        compiler = shlex.split(os.environ.get("CC", "cc"))
        if not compiler or shutil.which(compiler[0]) is None:
            compiler = next(([candidate] for candidate in ("cc", "gcc", "clang")
                             if shutil.which(candidate)), [])
        if not compiler:
            return None
        _c_build_dir = tempfile.TemporaryDirectory(prefix="madden_lzta_")
        suffix = ".dylib" if sys.platform == "darwin" else ".dll" if os.name == "nt" else ".so"
        so = Path(_c_build_dir.name) / ("core" + suffix)
        subprocess.run([*compiler, "-O2", "-fPIC", "-shared", "-o", str(so),
                        str(_C_SOURCE)], check=True, capture_output=True)
        lib = ctypes.CDLL(str(so))
        lib.lzta_parse.restype = ctypes.c_long
        lib.lzta_parse.argtypes = [ctypes.c_char_p, ctypes.c_long, ctypes.c_void_p,
                                   ctypes.c_void_p, ctypes.c_void_p]
        _lib = lib
    except (OSError, subprocess.CalledProcessError):
        _lib = None
    return _lib


def c_available() -> bool:
    return _load_c() is not None


def _parse_c(payload: bytes) -> list[tuple[int, int, int]]:
    lib = _load_c()
    cap = len(payload) // MIN_COPY + 1
    pos = (ctypes.c_long * cap)()
    ln = (ctypes.c_int * cap)()
    dist = (ctypes.c_int * cap)()
    count = lib.lzta_parse(payload, len(payload), pos, ln, dist)
    if count < 0:
        raise MemoryError("lzta_parse allocation failed")
    if count > cap:
        raise LztaError("lzta_parse returned more copies than its output capacity")
    return list(zip(pos[:count], ln[:count], dist[:count]))


def _parse_py(payload: bytes, match_finder) -> list[tuple[int, int, int]]:
    finder = match_finder(payload)
    copies, pos, n = [], 0, len(payload)
    while pos < n:
        length, distance = finder.search(pos)
        length = min(length, F, n - pos)
        if length >= MIN_COPY and 0 < distance <= WINDOW:
            copies.append((pos, length, distance))
            for offset in range(1, length):
                finder.skip(pos + offset)
            pos += length
        else:
            pos += 1
    return copies


def parse(payload: bytes, match_finder=None, use_c: bool | None = None):
    """Greedy parse -> list of copy tokens (pos, length, distance)."""
    if match_finder is None:
        if use_c is not False and _load_c() is not None:
            return _parse_c(bytes(payload))
        if use_c:
            raise RuntimeError("C core unavailable")
        match_finder = TreeMatchFinder
    return _parse_py(bytes(payload), match_finder)


PAGE = 4096        # stored-stream page: no control/token straddles a page end


def serialize_paged(payload: bytes, tokens) -> bytes:
    """Serialize a greedy parse with the retail 4096-byte stored-page rule.

    Reconstructed from all 961 main streams (docs/lzta_campaign/lanes/L5.md,
    L6.md, L9.md, L10.md, independently): offsets count from the stream start
    including the 5-byte header; no literal control+data or 3-byte copy crosses
    a page end; literal runs split at 127 with the 127 count carried across a
    page split; a page tail too small for a copy is padded with ``0x80``
    zero-length literal controls (before the last literal control when one
    byte would remain, after it when two would remain).
    """
    out = bytearray(HEADER)
    cursor = 0

    def literals(n: int, before_copy: bool) -> None:
        nonlocal cursor
        done = 0
        while True:
            rem = PAGE - len(out) % PAGE
            if n == 0:
                if before_copy and rem < 3:
                    out.extend(b"\x80" * rem)
                return
            k = min(n, F - done % F)
            if 1 + k > rem:
                k = rem - 1
            elif before_copy and k == n and rem - 1 - k == 1:
                out.append(0x80)
                continue
            elif before_copy and k == n and rem - 1 - k == 2:
                out.append(0x80 | k)
                out.extend(payload[cursor:cursor + k])
                cursor += k
                out.extend(b"\x80\x80")
                return
            out.append(0x80 | k)
            out.extend(payload[cursor:cursor + k])
            cursor += k
            n -= k
            done += k

    for token in tokens:
        if (not isinstance(token, (tuple, list)) or len(token) != 3
                or any(type(value) is not int for value in token)):
            raise LztaError("copy token must be three integers")
        pos, length, distance = token
        if not cursor <= pos <= len(payload):
            raise LztaError("copy tokens overlap or are out of order")
        if not MIN_COPY <= length <= F or pos + length > len(payload):
            raise LztaError("copy length is out of range")
        if not 0 < distance <= min(WINDOW, pos):
            raise LztaError("copy distance is out of range")
        if payload[pos:pos + length] != payload[pos - distance:pos - distance + length]:
            raise LztaError("copy token does not reproduce the payload")
        literals(pos - cursor, True)
        out.append(length)
        out.extend(distance.to_bytes(2, "little"))
        cursor = pos + length
    literals(len(payload) - cursor, False)
    out.append(0)
    return bytes(out)


def encode(payload: bytes, literal_policy=None, match_finder=None,
           use_c: bool | None = None) -> bytes:
    """Recipe-free encoder: payload -> stored stream (header included).

    With ``literal_policy=None`` the retail paged serializer is used.
    """
    payload = bytes(payload)
    tokens = parse(payload, match_finder, use_c)
    if literal_policy is None:
        return serialize_paged(payload, tokens)
    out = bytearray(HEADER)
    cursor = 0

    def literals(end, next_copy):
        nonlocal cursor
        chunks = list(literal_policy(payload, cursor, end - cursor, next_copy))
        if (any(type(c) is not int for c in chunks)
                or sum(chunks) != end - cursor
                or any(not 0 <= c <= F for c in chunks)):
            raise LztaError("literal_policy returned an invalid split")
        for chunk in chunks:
            out.append(0x80 | chunk)
            out.extend(payload[cursor:cursor + chunk])
            cursor += chunk

    for pos, length, distance in tokens:
        if pos > cursor:
            literals(pos, (length, distance))
        out.append(length)
        out += distance.to_bytes(2, "little")
        cursor = pos + length
    if cursor < len(payload):
        literals(len(payload), None)
    out.append(0)
    return bytes(out)


# ---------------------------------------------------------------- oracle
def all_longest_matches(payload: bytes, pos: int, window: int = WINDOW,
                        max_length: int = F) -> tuple[int, list[int]]:
    """Exhaustive: (longest length, all distances achieving it, ascending)."""
    limit = min(max_length, len(payload) - pos)
    best, dists = 0, []
    for distance in range(1, min(window, pos) + 1):
        src = pos - distance
        length = 0
        while length < limit and payload[src + length] == payload[pos + length]:
            length += 1
        if length > best:
            best, dists = length, [distance]
        elif length == best and length:
            dists.append(distance)
    return best, dists


def _main() -> None:
    import argparse
    import hashlib
    import json
    import time
    ap = argparse.ArgumentParser(description="Verify the encoder against retail streams")
    ap.add_argument("--root", default="build/us/extracted_records")
    ap.add_argument("--rom", default="Madden Football 64 (USA).z64")
    ap.add_argument("--python", action="store_true", help="force pure-Python core")
    args = ap.parse_args()
    root = Path(args.root)
    rom = Path(args.rom).read_bytes()
    manifest = json.loads((root / "manifest.json").read_text())
    exact = total = 0
    start = time.time()
    for entry in manifest["entries"]:
        if entry["encoding"] != "lz-type-1":
            continue
        payload = (root / entry["path"]).read_bytes()
        start_offset = entry["rom_start"]
        target = rom[start_offset:start_offset + entry["logical_stored_size"]]
        if hashlib.sha256(target).hexdigest() != entry["stored_sha256"]:
            raise SystemExit(f"retail stream hash mismatch for {entry['path']}")
        got = encode(payload, use_c=not args.python)
        total += 1
        exact += got == target
    print(f"{exact}/{total} retail streams exact in {time.time() - start:.1f}s")


if __name__ == "__main__":
    _main()
