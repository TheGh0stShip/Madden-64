"""Adversarial honesty audit of every registered semantic codec (lane 19).

Two checks, both run against every extracted retail record:

1. A recursive walk of every dict/list item of each codec's decoded JSON.  It rejects
   keys whose names advertise preserved, non-semantic bytes (raw/hex/base64/blob/opaque/
   stale/unread/residue/undecoded/unregistered/pad/trailer/unreferenced/verbatim), long
   hex/base64 strings, long lists of byte-sized ints and long lists of "0x...." word
   strings -- unless the field is on ALLOWLIST (with a documented reason), is empty /
   all-zero filler, or is covered by the codec's registered residue callback (and that
   callback reports a non-zero residue for the record, so the bytes are reported and
   not credited).

2. Semantic mutation: change one semantic leaf, re-encode, re-decode, and require that
   exactly that leaf changed (no other field moved, the edit was not silently dropped).

Known failures are marked expectedFailure with the reason in KNOWN_AUDIT_FAILURES /
KNOWN_MUTATION_FAILURES; they are reported, not hidden.  Run this file directly
(``python3 tests/test_semantic_honesty_audit.py --report``) for a per-codec summary.
"""

import json
import re
import sys
import unittest
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import semantic_formats  # noqa: E402

RECORDS = ROOT / "build/us/extracted_records"
HAVE_RECORDS = (RECORDS / "manifest.json").is_file()

KEY_MARKERS = re.compile(
    r"raw|hex|base64|blob|opaque|stale|unread|residue|undecoded|unregistered|"
    r"(^|_)pad(\d|_|$|ding)|trailer|unreferenced|verbatim", re.I)
HEX_STR = re.compile(r"(0x)?[0-9a-fA-F]{16,}")
B64_STR = re.compile(r"[A-Za-z0-9+/]{24,}={0,2}")
WORD_STR = re.compile(r"0x[0-9a-fA-F]+")
LONG_LIST = 16

# (module, normalised path regex, reason).  Paths use "[]" for every list index.
ALLOWLIST = (
    ("madden_texture", r"^/texels$|^/texels\[\]$",
     "texel colour indices: the image itself, one int per pixel"),
    ("madden_texture", r"^/palette_rgba5551$", "TLUT colours, one RGBA5551 word per entry"),
    ("madden_tnmf", r"^/texture_blocks\[\]/rows\[\]$", "texel rows of the model texture"),
    ("madden_tnmf", r"^/palette_rgba5551$", "TLUT colours"),
    ("madden_tnmf", r"^/bounds_trailer$",
     "decoded into named bounds fields (lane 5/T9); 'trailer' is its on-disk position"),
    ("madden_gfxaux_b", r"^/pixels(\[\])?$", "CI4/CI8 pixel rows, one hex digit per texel"),
    ("madden_gfxaux_b", r"^/bytes_per_row$", "row stride, a decoded dimension"),
    ("madden_gfxaux_c", r"(^|/)rows(\[\])?$", "CI4/CI8 pixel rows, one hex digit per texel"),
    ("madden_gfxaux_c", r"/packets\[\]\[\]$",
     "FLIC DELTA/BYTE_RUN literal and replicate pixel runs (Autodesk FLC standard)"),
    ("madden_gfxaux_c", r"/(weights|team_keys)$", "decoded per-team/per-situation tables"),
    ("madden_gfxaux_a", r"/xlat256$", "FLIC 256-entry colour translation table"),
    ("madden_gfxaux_a", r"/packets\[\]\[\]$", "FLIC delta pixel runs"),
    ("madden_replay", r"^/delegate/.*/packets\[\]\[\]$", "FLIC delta pixel runs"),
    ("madden_replay", r"^/delegate/.*/rows(\[\])?$", "FLIC pixel rows"),
    ("madden_replay", r"^/slot_ids$", "per-player roster slot numbers read by the replay player"),
    ("madden_audio", r"^/frames\[\]$", "BRR frame: header fields + 4-bit sample nibbles"),
    ("madden_gameplay", r"/(glyphs|bitmap|rows)", "font glyph pixels"),
    ("madden_tspr", r"^/frames\[\]/rows_ci4(\[\])?$", "CI4 sprite rows, one hex digit per texel"),
)

# Residue-like keys a codec's registered residue callback accounts for.
RESIDUE_COVERED = {
    "madden_replay": r"stale|(^|_)pad",  # runtime_residue_bytes: never-written spans
    "madden_ui_script": r"header_unread",  # unread_residue_bytes
    # residue_bytes (round 5): tool_tag + #67/#68 Win32/MFC42 trailers + bounds trailer
    "madden_tnmf": r"converter_residue|vertex_trailer|palette_trailer|residue_bytes",
    # unread_residue_bytes: #51 tail + archive-8 FLC stale pads / frame residue (lane 34)
    "madden_gfxaux_c": r"unreferenced_tail|residue_range|nonstandard_pad|frame_residue",
}

KNOWN_AUDIT_FAILURES = {
}
KNOWN_MUTATION_FAILURES = {}


def _norm(path):
    return re.sub(r"\[\d+\]", "[]", path)


def _allowed(module, path):
    return any(m == module and re.search(rx, _norm(path)) for m, rx, _ in ALLOWLIST)


def _empty(value):
    if value in (None, "", [], {}, 0):
        return True
    if isinstance(value, str):
        return set(value.lower().removeprefix("0x")) <= {"0"}
    if isinstance(value, list):
        return all(_empty(v) for v in value)
    if isinstance(value, dict):
        return all(_empty(v) for k, v in value.items())
    return False


def audit(doc, module, residue):
    """Yield (path, reason) for every non-allowlisted opaque-looking item."""
    covered = RESIDUE_COVERED.get(module) if residue > 0 else None

    def walk(v, path):
        if isinstance(v, dict):
            for key, child in v.items():
                sub = f"{path}/{key}"
                if (KEY_MARKERS.search(str(key)) and not _empty(child)
                        and not _allowed(module, sub)
                        and not (covered and re.search(covered, str(key)))
                        and not (key == "residue_bytes" and isinstance(child, int) and covered)):
                    yield sub, f"key '{key}' marks preserved bytes"
                yield from walk(child, sub)
        elif isinstance(v, list):
            in_covered = covered and any(re.search(covered, seg) for seg in path.split("/"))
            if len(v) >= LONG_LIST and not _allowed(module, path) and not in_covered:
                if all(isinstance(x, int) and not isinstance(x, bool) and 0 <= x < 256
                       for x in v) and not _empty(v):
                    yield path, f"list of {len(v)} byte ints"
                elif all(isinstance(x, str) and WORD_STR.fullmatch(x) for x in v):
                    yield path, f"list of {len(v)} hex words"
            for i, child in enumerate(v):
                yield from walk(child, f"{path}[{i}]")
        elif isinstance(v, str) and not _allowed(module, path):
            if HEX_STR.fullmatch(v) and not _empty(v):
                yield path, "long hex string"
            elif B64_STR.fullmatch(v) and re.search(r"[0-9+/]", v):
                yield path, "base64-like string"
    yield from walk(doc, "")


def decode_doc(codec, binary):
    module = codec.load()
    if codec.direct:
        doc = module.to_json(binary)
    elif codec.dict_model:
        doc = module.decode(binary)
    else:
        doc = module.to_json(module.decode(binary))
    return json.loads(json.dumps(doc))


def encode_doc(codec, doc):
    return codec.from_source(json.dumps(doc).encode())


def _records():
    manifest = json.loads((RECORDS / "manifest.json").read_text())
    for item in manifest["entries"]:
        codec = semantic_formats.codec_for(item["kind"], item["archive"], item["index"])
        if codec is not None and not codec.passthrough:
            yield item, codec


_AUDIT = None


def audit_all():
    """module -> {'records': n, 'findings': Counter-like dict of (path, reason) -> count}."""
    global _AUDIT
    if _AUDIT is None:
        _AUDIT = defaultdict(lambda: {"records": 0, "findings": defaultdict(int), "example": {}})
        for item, codec in _records():
            binary = (RECORDS / item["path"]).read_bytes()
            doc = decode_doc(codec, binary)
            residue = codec.residue_bytes(binary)
            slot = _AUDIT[codec.module]
            slot["records"] += 1
            for path, reason in audit(doc, codec.module, residue):
                key = (_norm(path), reason)
                slot["findings"][key] += 1
                slot["example"].setdefault(key, item["path"])
    return _AUDIT


# ---------------------------------------------------------------- mutation helpers
def _leaves(v, path=()):
    if isinstance(v, dict):
        for k, c in v.items():
            yield from _leaves(c, path + (k,))
    elif isinstance(v, list):
        for i, c in enumerate(v):
            yield from _leaves(c, path + (i,))
    else:
        yield path, v


def _get(doc, path):
    for p in path:
        doc = doc[p]
    return doc


def _set(doc, path, value):
    _get(doc, path[:-1])[path[-1]] = value


def _mutated(value):
    if isinstance(value, bool) or value is None:
        return None
    if isinstance(value, int):
        return value ^ 1
    if isinstance(value, str) and re.fullmatch(r"(0x)?[0-9a-fA-F]+", value) and len(value) >= 2:
        last = value[-1]
        return value[:-1] + ("1" if last == "0" else "0")
    return None


def _diff(a, b, path=()):
    if type(a) is not type(b) or not isinstance(a, (dict, list)):
        if a != b:
            yield path
        return
    if isinstance(a, dict):
        for k in a.keys() | b.keys():
            if k not in a or k not in b:
                yield path + (k,)
            else:
                yield from _diff(a[k], b[k], path + (k,))
    else:
        if len(a) != len(b):
            yield path
            return
        for i, (x, y) in enumerate(zip(a, b)):
            yield from _diff(x, y, path + (i,))


SKIP_LEAF_KEYS = re.compile(r"^(format|subtype|kind|codec|table|version)$")
SAMPLES = 6


def mutation_results(codec, binary):
    """Return (tried, failures): failures list of (path, problem)."""
    doc = decode_doc(codec, binary)
    leaves = [(p, v) for p, v in _leaves(doc)
              if len(p) >= 2 and _mutated(v) is not None
              and not any(isinstance(k, str) and SKIP_LEAF_KEYS.match(k) for k in p)
              and not any(isinstance(k, str) and KEY_MARKERS.search(k) for k in p)]
    if not leaves:
        return 0, [((), "no mutable semantic leaf")]
    step = max(1, len(leaves) // SAMPLES)
    tried, failures = 0, []
    for path, value in leaves[step // 2::step][:SAMPLES]:
        mutated = json.loads(json.dumps(doc))
        _set(mutated, path, _mutated(value))
        try:
            rebuilt = encode_doc(codec, mutated)
        except ValueError:
            continue  # encoder rejected an inconsistent edit: honest
        tried += 1
        if rebuilt == binary:
            failures.append((path, "edit silently dropped (binary unchanged)"))
            continue
        try:
            again = decode_doc(codec, rebuilt)
        except Exception as exc:  # noqa: BLE001
            failures.append((path, f"re-decode failed: {exc!r}"))
            continue
        changed = list(_diff(mutated, again))
        if changed:
            failures.append((path, f"re-decode differs at {changed[:4]}"))
    if tried == 0:
        failures.append(((), "every sampled edit was rejected by the encoder"))
    return tried, failures


def _first_record_per_module():
    """module -> [(item, codec)]: the first record of each (module, archive, subtype)."""
    out, seen = defaultdict(list), set()
    for item, codec in _records():
        key = (codec.module, item["archive"], item["index"] if codec.records else None)
        if key not in seen:
            seen.add(key)
            out[codec.module].append((item, codec))
    for extra in ((4, 46), (4, 51), (9, 44)):
        for item, codec in _records():
            if (item["archive"], item["index"]) == extra and (item, codec) not in out[codec.module]:
                out[codec.module].append((item, codec))
    return out


# A codec registered without being in the allowlist/known-failure tables is still audited.
MODULES = sorted({c.module for c in semantic_formats.CODECS if not c.passthrough})


class SemanticHonestyAuditTests(unittest.TestCase):
    def test_allowlist_regexes_compile(self):
        for module, rx, reason in ALLOWLIST:
            re.compile(rx)
            self.assertIn(module, MODULES)
            self.assertTrue(reason)

    def test_audit_catches_planted_payloads(self):
        bad = {"a": {"raw_bytes": "00ff", "x": list(range(40))},
               "stale_padding": [1, 2], "y": "deadbeefdeadbeefdeadbeef",
               "z": ["0x%04x" % i for i in range(20)], "pad": "",
               "ok_pad": "00000000"}
        found = {p for p, _ in audit(bad, "none", 0)}
        self.assertEqual(found, {"/a/raw_bytes", "/a/x", "/stale_padding", "/y", "/z"})
        self.assertNotIn("/stale_padding",
                         {p for p, _ in audit(bad, "madden_replay", 1)})
        # residue cover only applies when the callback actually reports residue
        self.assertIn("/stale_padding", {p for p, _ in audit(bad, "madden_replay", 0)})


def _make_audit_test(module):
    @unittest.skipUnless(HAVE_RECORDS, "requires extracted records")
    def test(self):
        slot = audit_all().get(module)
        if slot is None:
            self.skipTest(f"no records for {module}")
        bad = sorted(slot["findings"].items())
        msg = "\n".join(f"  {n}x {p}: {r} (e.g. {slot['example'][(p, r)]})"
                        for (p, r), n in bad[:20])
        self.assertEqual(bad, [], f"{module} preserves opaque fields:\n{msg}")
    if module in KNOWN_AUDIT_FAILURES:
        test.__doc__ = "KNOWN FAILURE: " + KNOWN_AUDIT_FAILURES[module]
        test = unittest.expectedFailure(test)
    return test


def _make_mutation_test(module):
    @unittest.skipUnless(HAVE_RECORDS, "requires extracted records")
    def test(self):
        first = _first_record_per_module().get(module)
        if first is None:
            self.skipTest(f"no records for {module}")
        bad = {}
        for item, codec in first:
            tried, failures = mutation_results(codec, (RECORDS / item["path"]).read_bytes())
            if failures:
                bad[item["path"]] = (tried, failures[:3])
        self.assertEqual(bad, {}, f"{module} semantic edits not reflected")
    if module in KNOWN_MUTATION_FAILURES:
        test.__doc__ = "KNOWN FAILURE: " + KNOWN_MUTATION_FAILURES[module]
        test = unittest.expectedFailure(test)
    return test


for _m in MODULES:
    setattr(SemanticHonestyAuditTests, f"test_audit_{_m}", _make_audit_test(_m))
    setattr(SemanticHonestyAuditTests, f"test_mutation_{_m}", _make_mutation_test(_m))


def report():
    for module, slot in sorted(audit_all().items()):
        print(f"== {module}: {slot['records']} records, {len(slot['findings'])} finding kinds")
        for (p, r), n in sorted(slot["findings"].items()):
            print(f"   {n:6d}x {p}: {r}  e.g. {slot['example'][(p, r)]}")
    for module, targets in sorted(_first_record_per_module().items()):
        for item, codec in targets:
            tried, failures = mutation_results(codec, (RECORDS / item["path"]).read_bytes())
            print(f"-- mutation {module} {item['path']}: {tried} edits, failures={failures}")



class ByteAccountingTest(unittest.TestCase):
    """Three-way accounting (asset_semantic_coverage): semantic+derived+residue
    (+unclaimed) covers every byte of every asset record, read from codec hooks."""

    def test_hook_contract_is_validated(self):
        import types
        import asset_semantic_coverage as cov

        class Fake:
            module = "fake"
            def __init__(self, fn):
                self.mod = types.SimpleNamespace(account=fn)
            def load(self):
                return self.mod
        row, used = cov.account_record(Fake(lambda b: {"semantic": 3, "derived": 1,
                                                        "residue": 0}), b"abcd")
        self.assertTrue(used)
        self.assertEqual(row, {"semantic": 3, "derived": 1, "residue": 0, "unclaimed": 0})
        with self.assertRaises(ValueError):
            cov.account_record(Fake(lambda b: {"semantic": 1}), b"abcd")
        with self.assertRaises(ValueError):
            cov.account_record(Fake(lambda b: {"semantic": 4, "pad": 0}), b"abcd")
        class MissingHook:
            module = "missing_hook"
            def load(self):
                return types.SimpleNamespace()
        with self.assertRaisesRegex(ValueError, "no explicit account hook"):
            cov.account_record(MissingHook(), b"abcd")
        self.assertEqual(cov.account_record(None, b"xy")[0]["unclaimed"], 2)

    @unittest.skipUnless(HAVE_RECORDS, "retail records not extracted")
    def test_every_asset_byte_accounted_once(self):
        import asset_semantic_coverage as cov
        manifest = json.loads((RECORDS / "manifest.json").read_text())
        assets = [e for e in manifest["entries"] if e["kind"] not in cov.NON_ASSET_KINDS]
        rows = cov.coverage(RECORDS)
        total = cov.totals(rows)
        self.assertEqual(total["records"], len(assets) + 4)
        self.assertEqual(total["records"], 1349)
        self.assertEqual(total["bytes"],
                         sum(e["expanded_size"] for e in assets) + 2848)
        self.assertEqual(total["semantic"], 13519868)
        self.assertEqual(total["derived"], 159845)
        self.assertEqual(total["residue"], 4810)
        self.assertEqual(sum(total[b] for b in cov.BUCKETS), total["bytes"])
        self.assertEqual(total["unclaimed"], 0)


if __name__ == "__main__":
    if "--report" in sys.argv:
        report()
    else:
        unittest.main()
