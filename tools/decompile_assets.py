#!/usr/bin/env python3
"""Create editable semantic sources for supported Madden 64 asset records."""

from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path

import madden_texture
import madden_jpeg
import madden_tmot
import madden_tspr


MANIFEST_FORMAT = "madden64-semantic-assets/v1"


def digest(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def read_object(path: Path) -> dict:
    value = json.loads(path.read_text())
    if not isinstance(value, dict):
        raise ValueError(f"{path}: expected a JSON object")
    return value


def texture_source_path(path: str) -> Path:
    source = Path(path)
    if not source.name.endswith(".texture.bin"):
        raise ValueError(f"unexpected texture path {path}")
    return source.with_name(source.name.removesuffix(".texture.bin") + ".texture.json")


def tmot_source_path(path: str) -> Path:
    source = Path(path)
    if source.suffix != ".tmot":
        raise ValueError(f"unexpected TMot path {path}")
    return source.with_suffix(".tmot.json")


def tspr_source_path(path: str) -> Path:
    source = Path(path)
    if source.suffix != ".tspr":
        raise ValueError(f"unexpected TSpr path {path}")
    return source.with_suffix(".tspr.json")


def decompile(expanded: Path, output: Path) -> dict:
    expanded_manifest_path = expanded / "manifest.json"
    expanded_manifest = read_object(expanded_manifest_path)
    if expanded_manifest.get("format") != "madden64-expanded-records/v2":
        raise ValueError("expanded-record manifest must use format v2")
    entries = []
    for item in expanded_manifest.get("entries", []):
        kind = item.get("kind")
        if kind not in ("jpeg_image", "texture", "tmot_animation", "tspr_sprite"):
            continue
        binary = (expanded / item["path"]).read_bytes()
        if digest(binary) != item["expanded_sha256"]:
            raise ValueError(f"expanded asset digest differs at {item['path']}")
        if kind == "texture":
            texture = madden_texture.decode(binary)
            semantic = madden_texture.to_json(texture)
            rebuilt = madden_texture.encode(madden_texture.from_json(semantic))
            if rebuilt != binary:
                raise ValueError(f"semantic texture round trip differs at {item['path']}")
            relative = texture_source_path(item["path"])
            serialized = (json.dumps(semantic, indent=2) + "\n").encode()
        elif kind == "jpeg_image":
            # JPEG is already a standardized, directly editable source format.
            # Parse the full marker/scan structure before accepting it.
            madden_jpeg.inspect(binary)
            relative = Path(item["path"])
            serialized = binary
        elif kind == "tmot_animation":
            animation = madden_tmot.decode(binary)
            semantic = madden_tmot.to_json(animation)
            rebuilt = madden_tmot.encode(madden_tmot.from_json(semantic))
            if rebuilt != binary:
                raise ValueError(f"semantic TMot round trip differs at {item['path']}")
            relative = tmot_source_path(item["path"])
            serialized = (json.dumps(semantic, indent=2) + "\n").encode()
        else:
            sprite = madden_tspr.decode(binary)
            semantic = madden_tspr.to_json(sprite)
            rebuilt = madden_tspr.encode(madden_tspr.from_json(semantic))
            if rebuilt != binary:
                raise ValueError(f"semantic TSpr round trip differs at {item['path']}")
            relative = tspr_source_path(item["path"])
            serialized = (json.dumps(semantic, indent=2) + "\n").encode()
        destination = output / relative
        destination.parent.mkdir(parents=True, exist_ok=True)
        destination.write_bytes(serialized)
        entries.append({
            "archive": item["archive"],
            "index": item["index"],
            "kind": kind,
            "path": relative.as_posix(),
            "source_sha256": digest(serialized),
            "expanded_sha256": item["expanded_sha256"],
            "expanded_size": item["expanded_size"],
        })
    manifest = {
        "format": MANIFEST_FORMAT,
        "expanded_manifest_sha256": digest(expanded_manifest_path.read_bytes()),
        "records": len(entries),
        "expanded_bytes": sum(item["expanded_size"] for item in entries),
        "kinds": {
            kind: sum(item["kind"] == kind for item in entries)
            for kind in sorted({item["kind"] for item in entries})
        },
        "entries": entries,
    }
    output.mkdir(parents=True, exist_ok=True)
    (output / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    return manifest


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("expanded", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    try:
        manifest = decompile(args.expanded, args.output)
    except (KeyError, OSError, TypeError, ValueError, json.JSONDecodeError) as error:
        parser.exit(1, f"decompile_assets: {error}\n")
    print(f"decompiled {manifest['records']} semantic assets "
          f"({manifest['expanded_bytes']} bytes) into {args.output}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
