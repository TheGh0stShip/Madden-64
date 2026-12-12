#!/usr/bin/env python3
"""Create editable semantic sources for supported Madden 64 asset records."""

from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path

import semantic_formats


MANIFEST_FORMAT = "madden64-semantic-assets/v1"


def digest(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def read_object(path: Path) -> dict:
    value = json.loads(path.read_text())
    if not isinstance(value, dict):
        raise ValueError(f"{path}: expected a JSON object")
    return value


def decompile(expanded: Path, output: Path) -> dict:
    expanded_manifest_path = expanded / "manifest.json"
    expanded_manifest = read_object(expanded_manifest_path)
    if expanded_manifest.get("format") != "madden64-expanded-records/v3":
        raise ValueError("expanded-record manifest must use format v2")
    entries = []
    for item in expanded_manifest.get("entries", []):
        kind = item.get("kind")
        codec = semantic_formats.codec_for(kind, int(item["archive"]), int(item["index"]))
        if codec is None:
            continue
        binary = (expanded / item["path"]).read_bytes()
        if digest(binary) != item["expanded_sha256"]:
            raise ValueError(f"expanded asset digest differs at {item['path']}")
        try:
            serialized = codec.to_source(binary)
        except ValueError as error:
            raise ValueError(f"{item['path']}: {error}") from error
        relative = codec.source_path(item["path"])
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
