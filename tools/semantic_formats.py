#!/usr/bin/env python3
"""Registry of honestly decoded Madden 64 asset formats.

Each JSON-backed format module must expose ``decode(bytes)``, ``encode(obj)``,
``to_json(obj)`` and ``from_json(dict)``.  A codec is only registered here
after every retail record of its family round-trips byte-for-byte through the
structured JSON model; opaque byte wrappers are never registered.
"""

from __future__ import annotations

import importlib
import json
import struct
from dataclasses import dataclass
from pathlib import Path


@dataclass(frozen=True)
class Codec:
    kind: str
    module: str
    suffix: str
    archives: frozenset[int] | None = None  # None: every archive
    passthrough: bool = False  # standard file format kept verbatim (JPEG)
    direct: bool = False  # module.to_json(bytes) -> dict, module.from_json(dict) -> bytes
    dict_model: bool = False  # module.decode(bytes) -> JSON dict, module.encode(dict) -> bytes
    excluded: frozenset[tuple[int, int]] = frozenset()  # (archive, index) not defensible
    records: frozenset[tuple[int, int]] | None = None  # restrict to these (archive, index)
    # module.<residue> (bytes) -> int: bytes rebuilt exactly but kept verbatim because
    # no consumer reads them and no derivation exists; reported, never credited.
    residue: str | None = None

    def handles(self, kind: str, archive: int, index: int | None = None) -> bool:
        if kind != self.kind or (self.archives is not None and archive not in self.archives):
            return False
        if self.records is not None and (index is None or (archive, index) not in self.records):
            return False
        return index is None or (archive, index) not in self.excluded

    def residue_bytes(self, binary: bytes) -> int:
        return getattr(self.load(), self.residue)(binary) if self.residue else 0

    def load(self):
        return importlib.import_module(self.module)

    def source_path(self, path: str) -> Path:
        if self.passthrough:
            return Path(path)
        source = Path(path)
        return source.with_name(source.name.split(".", 1)[0] + self.suffix)

    def to_source(self, binary: bytes) -> bytes:
        module = self.load()
        if self.passthrough:
            module.inspect(binary)
            return binary
        if self.direct:
            semantic = module.to_json(binary)
            rebuilt = module.from_json(json.loads(json.dumps(semantic)))
        elif self.dict_model:
            semantic = module.decode(binary)
            rebuilt = module.encode(json.loads(json.dumps(semantic)))
        else:
            semantic = module.to_json(module.decode(binary))
            rebuilt = module.encode(module.from_json(json.loads(json.dumps(semantic))))
        if rebuilt != binary:
            raise ValueError(f"{self.kind} semantic round trip differs")
        return (json.dumps(semantic, indent=2) + "\n").encode()

    def from_source(self, source: bytes) -> bytes:
        module = self.load()
        if self.passthrough:
            module.inspect(source)
            return source
        value = json.loads(source)
        if not isinstance(value, dict):
            raise ValueError(f"semantic {self.kind} source is not a JSON object")
        try:
            if self.direct:
                return module.from_json(value)
            if self.dict_model:
                return module.encode(value)
            return module.encode(module.from_json(value))
        except (KeyError, TypeError, AttributeError, IndexError, struct.error,
                UnicodeError, OverflowError) as exc:
            raise ValueError(f"malformed semantic {self.kind} source: {exc!r}") from exc


CODECS: tuple[Codec, ...] = (
    Codec("texture", "madden_texture", ".texture.json"),
    # Standard JFIF files.  Lane 23 audit: no trailing bytes after EOI (rejected by
    # inspect), no marker fill bytes; APPn/COM metadata (JFIF, Photoshop APP13,
    # Adobe APP14, COM) is parsed and retained as authored standard metadata;
    # the corpus has no unread JPEG residue.
    Codec("jpeg_image", "madden_jpeg", "", passthrough=True,
          residue="metadata_residue_bytes"),
    Codec("tmot_animation", "madden_tmot", ".tmot.json"),
    Codec("audio_stream", "madden_audio", ".audio.json"),
    Codec("tnmf_model", "madden_tnmf", ".tnmf.json", residue="residue_bytes"),
    Codec("graphics_auxiliary", "madden_gfxaux_b", ".graphics.json", frozenset({3})),
    # Archive 9 (RP16.md): bit layouts taken from the overlay1 replay recorder/player
    # (RP7.md).  Record 44's never-written, never-read spans hold stale RAM (RP8, round4
    # S9a/S9c/R9); they are rebuilt verbatim and reported as runtime residue, not credited.
    Codec("graphics_auxiliary", "madden_replay", ".graphics.json", frozenset({9}),
          dict_model=True, residue="runtime_residue_bytes"),
    Codec("graphics_auxiliary", "madden_gfxaux_a", ".graphics.json", frozenset({1}),
          dict_model=True, residue="residue_bytes"),
    # Archive 4 #43/#44 UI display-script banks (round4 Q43a/Q43b/Q44a/Q44b/R7/R10).
    # Seven script headers have no reader; only bytes off the derived header are residue.
    Codec("graphics_auxiliary", "madden_ui_script", ".graphics.json", frozenset({4}),
          dict_model=True, records=frozenset({(4, 43), (4, 44)}),
          residue="unread_residue_bytes"),
    # Archive 4: #46 op lengths from D_80072C1C (Q46a/Q46b), #47 trailers from
    # func_8001DA90/func_8001DF98 disassembly (Q47a/Q47b/R3), #54-56 keyframe scripts
    # from overlay1 func_800AABC4/func_800AAED4 (Q54/Q55/Q56/Q5X/R2).
    Codec("graphics_auxiliary", "madden_gfxaux_c", ".graphics.json", frozenset({4, 8}),
          dict_model=True, excluded=frozenset({(4, 43), (4, 44)}),
          residue="unread_residue_bytes"),
    # Manifest kind is historical: both records are 4bpp bitmap fonts (lane P1).
    Codec("gameplay_table", "madden_gameplay", ".font.json",
          residue="converter_residue_bytes"),
    Codec("roster_database", "madden_roster", ".roster.json", direct=True,
          residue="unread_residue_bytes"),
    # Archive 14 TSpr sprites (round 5 lanes 9/10/24): every structural field is derived;
    # unk6, group_flag and the unread mirror bit are reported as residue, not credited.
    Codec("tspr_sprite", "madden_tspr", ".tspr.json", residue="unread_residue_bytes"),
)


def codec_for(kind: str, archive: int, index: int | None = None) -> Codec | None:
    for codec in CODECS:
        if codec.handles(kind, archive, index):
            return codec
    return None
