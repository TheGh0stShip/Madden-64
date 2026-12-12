#!/usr/bin/env python3
"""Load Madden 64's source-owned cartridge layout ledgers.

The record and physical-map TSV files are inputs to the full packer.  They are
not regenerated from a retail ROM during packing.  The only table bit not
expressible by the existing record ledger is the flag on raw records; those
105 exceptions are kept in a small, explicit companion ledger.
"""

from __future__ import annotations

import csv
from dataclasses import dataclass
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
ROM_SIZE = 0xC00000


@dataclass(frozen=True)
class RecordLayout:
    archive: int
    index: int
    rom_start: int
    rom_end: int
    stored_extent: int
    logical_stored_size: int
    alignment_bytes: int
    expanded_size: int
    encoding: str
    kind: str
    flagged: bool


@dataclass(frozen=True)
class ArchiveLayout:
    index: int
    start: int
    end: int
    table_size: int
    records: int


@dataclass(frozen=True)
class CartridgeLayout:
    records: tuple[RecordLayout, ...]
    archives: tuple[ArchiveLayout, ...]
    tail_start: int
    tail_size: int


def _rows(path: Path) -> list[dict[str, str]]:
    with path.open(newline="") as stream:
        rows = list(csv.DictReader(stream, delimiter="\t"))
    if not rows:
        raise ValueError(f"{path}: empty ledger")
    return rows


def _number(text: str) -> int:
    return int(text, 0)


def _map_value(text: str) -> int | str | None:
    if text == "-":
        return None
    if text == "tail":
        return text
    return int(text)


def _map_row(row: dict[str, str]) -> tuple[int, int, str, int | str | None, int | None]:
    return (_number(row["rom_start"]), _number(row["rom_end"]), row["kind"],
            _map_value(row["archive"]), _map_value(row["record"]))


def load_layout(config: Path = ROOT / "config/us") -> CartridgeLayout:
    file_rows = _rows(config / "rom_files.tsv")
    map_rows = _rows(config / "rom_map.tsv")
    flag_rows = _rows(config / "flagged_raw_records.tsv")

    cursor = 0
    for row in map_rows:
        start, end = _number(row["rom_start"]), _number(row["rom_end"])
        if start != cursor or end <= start or end - start != _number(row["size"]):
            raise ValueError(f"rom_map.tsv: discontinuity at 0x{cursor:X}")
        cursor = end
    if cursor != ROM_SIZE:
        raise ValueError(f"rom_map.tsv: ends at 0x{cursor:X}, expected 0x{ROM_SIZE:X}")

    raw_flags = {(int(row["archive"]), int(row["index"])) for row in flag_rows}
    if len(raw_flags) != len(flag_rows):
        raise ValueError("flagged_raw_records.tsv: duplicate key")

    records = []
    keys = set()
    for row in file_rows:
        key = (int(row["archive"]), int(row["index"]))
        if key in keys:
            raise ValueError(f"rom_files.tsv: duplicate record {key}")
        keys.add(key)
        start, end = _number(row["rom_start"]), _number(row["rom_end"])
        extent = int(row["stored_extent"])
        logical = int(row["logical_stored_size"])
        alignment = int(row["alignment_bytes"])
        encoding = row["encoding"]
        if end - start != extent or logical + alignment != extent:
            raise ValueError(f"rom_files.tsv: invalid extent for record {key}")
        if encoding not in ("raw", "lz-type-1"):
            raise ValueError(f"rom_files.tsv: unsupported encoding for record {key}")
        if key in raw_flags and encoding != "raw":
            raise ValueError(f"flagged_raw_records.tsv: {key} is not raw")
        records.append(RecordLayout(
            key[0], key[1], start, end, extent, logical, alignment,
            int(row["expanded_size"]), encoding, row["kind"],
            encoding == "lz-type-1" or key in raw_flags,
        ))
    if raw_flags - keys:
        raise ValueError("flagged_raw_records.tsv: key absent from rom_files.tsv")
    if len(records) != 1353:
        raise ValueError(f"rom_files.tsv: expected 1353 records, got {len(records)}")

    by_archive: dict[int, list[RecordLayout]] = {}
    for record in records:
        by_archive.setdefault(record.archive, []).append(record)
    for archive, rows in by_archive.items():
        rows.sort(key=lambda item: item.index)
        if [item.index for item in rows] != list(range(len(rows))):
            raise ValueError(f"rom_files.tsv: archive {archive} indices are not contiguous")

    tables = {}
    for row in map_rows:
        if row["kind"] == "archive_table":
            archive = int(row["archive"])
            if archive in tables:
                raise ValueError(f"rom_map.tsv: duplicate archive {archive} table")
            tables[archive] = (_number(row["rom_start"]), _number(row["rom_end"]))
    tail_tables = [row for row in map_rows if row["kind"] == "tail_archive_table"]
    padding = [row for row in map_rows if row["kind"] == "unused_padding"]
    if len(tail_tables) != 1 or len(padding) != 1:
        raise ValueError("rom_map.tsv: expected one tail table and one unused-padding row")
    tail_start = _number(tail_tables[0]["rom_start"])
    tail_end = _number(padding[0]["rom_start"])

    starts = [0] * 15
    next_start = tail_start
    for archive in reversed(range(15)):
        if archive in tables:
            next_start = tables[archive][0]
        starts[archive] = next_start
    archives = []
    for archive in range(15):
        start = starts[archive]
        end = starts[archive + 1] if archive + 1 < 15 else tail_start
        rows = by_archive.get(archive, [])
        if rows:
            table_start, table_end = tables[archive]
            if table_start != start or table_end - table_start != 12 * len(rows):
                raise ValueError(f"rom_map.tsv: invalid archive {archive} table")
            if rows[0].rom_start != table_end or rows[-1].rom_end != end:
                raise ValueError(f"rom_files.tsv: archive {archive} does not fill its bounds")
            table_size = table_end - table_start
        else:
            if archive in tables or start != end:
                raise ValueError(f"archive {archive}: invalid empty slot")
            table_size = 0
        archives.append(ArchiveLayout(archive, start, end, table_size, len(rows)))

    # Cross-check every main-region physical-map row against the record ledger.
    # This prevents a gap-free but mislabeled/stale rom_map.tsv from silently
    # supplying archive boundaries to the packer.
    expected_map = [
        (0, 0x40, "rom_header", None, None),
        (0x40, 0x1000, "ipl3", None, None),
        (0x1000, archives[0].start, "boot_loader", None, None),
    ]
    for archive in archives:
        if not archive.records:
            continue
        expected_map.append((archive.start, archive.start + archive.table_size,
                             "archive_table", archive.index, None))
        for record in by_archive[archive.index]:
            logical_end = record.rom_start + record.logical_stored_size
            if logical_end > record.rom_start:
                expected_map.append((record.rom_start, logical_end, record.kind,
                                     archive.index, record.index))
            if logical_end < record.rom_end:
                expected_map.append((logical_end, record.rom_end, "record_alignment",
                                     archive.index, record.index))
    actual_main_map = [_map_row(row) for row in map_rows
                       if _number(row["rom_end"]) <= tail_start]
    if actual_main_map != expected_map:
        raise ValueError("rom_map.tsv: main physical rows disagree with rom_files.tsv")

    # The tail's payload semantics live in tail-archive.json, but its physical
    # table/record/padding structure is source-owned here and must be coherent.
    tail_table = tail_tables[0]
    table_start, table_end = _number(tail_table["rom_start"]), _number(tail_table["rom_end"])
    if (_map_row(tail_table)[3:] != ("tail", None) or table_start != tail_start
            or (table_end - table_start) % 12 != 0):
        raise ValueError("rom_map.tsv: invalid tail archive table")
    tail_count = (table_end - table_start) // 12
    tail_rows = [row for row in map_rows
                 if _number(row["rom_start"]) >= table_end
                 and _number(row["rom_end"]) <= tail_end
                 and row["kind"] != "unused_padding"]
    seen_tail_records = []
    for row in tail_rows:
        archive_value, record_value = _map_row(row)[3:]
        if archive_value != "tail" or not isinstance(record_value, int):
            raise ValueError("rom_map.tsv: invalid tail record ownership")
        if row["kind"] != "record_alignment" and record_value not in seen_tail_records:
            seen_tail_records.append(record_value)
    if seen_tail_records != list(range(tail_count)):
        raise ValueError("rom_map.tsv: tail record indices disagree with its table")
    padding_row = padding[0]
    if (_map_row(padding_row) != (tail_end, ROM_SIZE, "unused_padding", None, None)
            or not tail_rows or _number(tail_rows[0]["rom_start"]) != table_end
            or _number(tail_rows[-1]["rom_end"]) != tail_end):
        raise ValueError("rom_map.tsv: invalid tail extent or padding")
    return CartridgeLayout(tuple(records), tuple(archives), tail_start, tail_end - tail_start)


def archive_table(layout: CartridgeLayout, archive: ArchiveLayout) -> bytes:
    table = bytearray()
    rows = sorted((row for row in layout.records if row.archive == archive.index),
                  key=lambda row: row.index)
    if len(rows) != archive.records:
        raise ValueError(f"archive {archive.index}: record count differs")
    for row in rows:
        flags = row.logical_stored_size | 0x80000000 if row.flagged else 0
        table.extend((row.rom_start - archive.start).to_bytes(4, "big"))
        table.extend(row.expanded_size.to_bytes(4, "big"))
        table.extend(flags.to_bytes(4, "big"))
    if len(table) != archive.table_size:
        raise ValueError(f"archive {archive.index}: table size differs")
    return bytes(table)
