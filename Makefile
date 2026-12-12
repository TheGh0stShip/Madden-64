PYTHON ?= python3
N64DK_ROOT ?= $(abspath ../n64-decomp-kit)
N64DK_PYTHON ?= $(N64DK_ROOT)/.venv/bin/python
N64DK := PYTHONPATH=$(N64DK_ROOT) $(N64DK_PYTHON) -m n64dk
ROM ?= Madden Football 64 (USA).z64
PACK_INPUTS ?= build/us/pack-inputs
LINKED_PROGRAMS ?= build/us/linked
PACKED_ROM ?= build/us/madden64.z64
EXPANDED_RECORDS ?= build/us/extracted_records
FULL_PACK_INPUTS ?= build/us/full-pack-inputs
FULL_PACKED_ROM ?= build/us/madden64-all-records.z64
SEMANTIC_ASSETS ?= build/us/decompiled_assets
IPL3 ?= build/us/ipl3.6102_7101.bin

.PHONY: verify survey audit attack extract-assets candidates match match-c match-asm check report research research-functions-catalog research-functions
.PHONY: extract-pack-inputs link-programs pack-rom rebuild-rom
.PHONY: decompile-assets extract-full-pack-inputs build-ipl3 pack-all-records rebuild-all-records

verify:
	$(PYTHON) tools/verify_rom.py "$(ROM)"

survey: verify
	$(N64DK) survey "$(ROM)" --out build/us/survey

audit: decompile-assets
	$(PYTHON) tools/audit_rom_layout.py "$(ROM)" build/us/survey/main_segment.bin
	$(PYTHON) tools/make_overlay_images.py
	PYTHONPATH=$(N64DK_ROOT) $(N64DK_PYTHON) tools/discover_variant_overlays.py --n64dk "$(N64DK_ROOT)"
	$(N64DK) functions build/us/audit/overlay_1.z64 --out build/us/audit/overlay_1_functions
	$(N64DK) functions build/us/audit/overlay_4.z64 --out build/us/audit/overlay_4_functions

attack: audit
	$(PYTHON) tools/analyze_attack_surface.py

extract-assets: survey
	PYTHONPATH=$(N64DK_ROOT) $(N64DK_PYTHON) tools/extract_assets.py \
		"$(ROM)" build/us/survey/main_segment.bin --out "$(EXPANDED_RECORDS)"

extract-pack-inputs: verify
	PYTHONPATH=$(N64DK_ROOT) $(N64DK_PYTHON) tools/pack_rom.py extract "$(ROM)" "$(PACK_INPUTS)"

link-programs: survey
	PYTHONPATH=$(N64DK_ROOT) $(N64DK_PYTHON) tools/link_programs.py "$(LINKED_PROGRAMS)"

pack-rom: link-programs extract-pack-inputs
	PYTHONPATH=$(N64DK_ROOT) $(N64DK_PYTHON) tools/pack_rom.py pack "$(PACK_INPUTS)" "$(LINKED_PROGRAMS)" "$(PACKED_ROM)"

rebuild-rom: link-programs extract-pack-inputs
	PYTHONPATH=$(N64DK_ROOT) $(N64DK_PYTHON) tools/pack_rom.py pack "$(PACK_INPUTS)" "$(LINKED_PROGRAMS)" "$(PACKED_ROM)"

extract-full-pack-inputs: extract-assets
	PYTHONPATH=$(N64DK_ROOT) $(N64DK_PYTHON) tools/pack_all_records.py extract \
		"$(ROM)" build/us/survey/main_segment.bin "$(EXPANDED_RECORDS)" "$(FULL_PACK_INPUTS)"

decompile-assets: extract-assets
	$(PYTHON) tools/decompile_assets.py "$(EXPANDED_RECORDS)" "$(SEMANTIC_ASSETS)"

build-ipl3:
	PYTHONPATH=$(N64DK_ROOT) $(N64DK_PYTHON) tools/build_ipl3.py "$(IPL3)" --compare-rom "$(ROM)"

pack-all-records: link-programs extract-full-pack-inputs decompile-assets build-ipl3
	PYTHONPATH=$(N64DK_ROOT) $(N64DK_PYTHON) tools/pack_all_records.py pack \
		"$(FULL_PACK_INPUTS)" "$(EXPANDED_RECORDS)" "$(LINKED_PROGRAMS)" "$(FULL_PACKED_ROM)" \
		--semantic-assets "$(SEMANTIC_ASSETS)" --ipl3 "$(IPL3)"

rebuild-all-records: pack-all-records

candidates:
	$(PYTHON) tools/rank_overlay_candidates.py

.NOTPARALLEL: match
match: match-c match-asm

match-c: audit
	$(PYTHON) tools/filter_manifest_sources.py \
		config/us/matching_ido_sources.tsv build/us/matching_ido_c_sources.tsv .c
	$(N64DK) match-batch --project . \
		--rom "$(ROM)" \
		config/us/matching_loader_kmc_units.tsv=kmc+builtin
	$(PYTHON) tools/make_analysis_rom.py build/us/survey/main_segment.bin build/us/main_unpacked.z64
	$(N64DK) match-batch --project . \
		--rom build/us/main_unpacked.z64 \
		--symbols build/us/survey/symbol_addrs.txt \
		--symbols config/us/functions_resident.toml \
		--symbols config/us/symbol_addrs.txt \
		build/us/matching_ido_c_sources.tsv=ido5.3 \
		config/us/matching_kmc_units.tsv=kmc+builtin
	$(N64DK) match-batch --project . \
		--rom build/us/audit/overlay_1_composite.z64 \
		--symbols build/us/survey/symbol_addrs.txt \
		--symbols config/us/functions_overlay1.toml \
		--symbols config/us/symbol_addrs.txt \
		build/us/matching_overlay1_kmc_composite.tsv=kmc+builtin
	$(N64DK) match-batch --project . \
		--rom build/us/audit/overlay_2_composite.z64 \
		--symbols build/us/survey/symbol_addrs.txt \
		--symbols build/us/audit/overlay_2_functions/symbol_addrs.txt \
		--symbols config/us/symbol_addrs.txt \
		build/us/matching_overlay2_kmc_composite.tsv=kmc+builtin
	$(N64DK) match-batch --project . \
		--rom build/us/audit/overlay_4_composite.z64 \
		--symbols build/us/survey/symbol_addrs.txt \
		--symbols config/us/functions_overlay4.toml \
		--symbols config/us/symbol_addrs.txt \
		build/us/matching_overlay4_kmc_composite.tsv=kmc+builtin
	$(N64DK) match-batch --project . \
		--rom build/us/audit/overlay_5_composite.z64 \
		--symbols build/us/survey/symbol_addrs.txt \
		--symbols build/us/audit/overlay_5_functions/symbol_addrs.txt \
		--symbols config/us/symbol_addrs.txt \
		build/us/matching_overlay5_kmc_composite.tsv=kmc+builtin

match-asm: audit
	$(PYTHON) tools/filter_manifest_sources.py \
		config/us/matching_ido_sources.tsv build/us/matching_ido_asm_units.tsv .s
	$(N64DK) match-batch --project . \
		--rom "$(ROM)" \
		config/us/matching_loader_asm_units.tsv=as
	$(PYTHON) tools/make_analysis_rom.py build/us/survey/main_segment.bin build/us/main_unpacked.z64
	$(N64DK) match-batch --project . \
		--rom build/us/main_unpacked.z64 \
		--symbols build/us/survey/symbol_addrs.txt \
		--symbols config/us/functions_resident.toml \
		--symbols config/us/symbol_addrs.txt \
		build/us/matching_ido_asm_units.tsv=ido5.3 \
		config/us/matching_asm_units.tsv=as \
		config/us/matching_startup_asm_units.tsv=gnu-as \
		config/us/matching_rsp_asm_units.tsv=gnu-as \
		config/us/matching_rsp_graphics_asm_units.tsv=rsp-as
	$(N64DK) match-batch --project . \
		--rom build/us/audit/overlay_1_composite.z64 \
		--symbols build/us/survey/symbol_addrs.txt \
		--symbols config/us/functions_resident.toml \
		--symbols config/us/functions_overlay1.toml \
		build/us/matching_overlay1_asm_composite.tsv=as
	$(N64DK) match-batch --project . \
		--rom build/us/audit/overlay_4_composite.z64 \
		--symbols build/us/survey/symbol_addrs.txt \
		--symbols config/us/functions_overlay4.toml \
		build/us/matching_overlay4_asm_composite.tsv=as

check: audit extract-full-pack-inputs decompile-assets
	PYTHONPATH=tools:$(N64DK_ROOT) $(N64DK_PYTHON) -m unittest discover -s tests -v

report:
	PYTHONPATH=tools:$(N64DK_ROOT) $(N64DK_PYTHON) tools/generate_decomp_report.py

research:
	$(PYTHON) tools/research_upstreams.py --rounds 500

research-functions-catalog: match
	$(PYTHON) tools/build_function_research_catalog.py

research-functions: research-functions-catalog
	$(PYTHON) tools/research_functions.py
