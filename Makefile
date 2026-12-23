# POWER STONE decomp. Every target runs the repo's own scripts; see README.md.
#
# The matching build (TOOLCHAIN.md):
#   make setup GDI="your disc.gdi"   read your disc and split the executable (once)
#   make, make match                 rebuild 1ST_READ.BIN from asm/ and src/ and check it matches the original
#   make c                           build the executable from the C on the movable split (build/mbuild/game.bin)
#   make disc GDI="your disc.gdi"    the same, plus a copy of your disc with it (build/disc-cbuild/)
#   make shift                       prove relocatability by linking image and BSS at +0x20 and +0x40
#   make shift-disc GDI="disc.gdi"   build a bootable +0x20-shifted disc (build/disc-shifted/)
#   make progress                    where the decomp stands
#
# Tests that need no disc (TESTING.md):
#   make check                       unit tests of the port, the engine code and the tools, in seconds
#   make dc-check                    compile and link the whole Dreamcast gcc port around placeholder data
#
# The Dreamcast gcc port (PORTS.md); dc/Makefile has the recipes, JOBS=N sets the parallel jobs (default 4):
#   make dc                          build/dc/1ST_READ.BIN
#   make dc-disc GDI="disc.gdi"      the same on a copy of your disc (build/dc/disc/)
#   make dc-verify GDI="disc.gdi"    boot it in Flycast 2.7, check it and compare it with your disc (FLYCAST_EXE=...)
#   make dc-toolchain                fetch and build sh-elf-gcc and SH4ZAM into tools/

.PHONY: match setup c disc shift shift-disc progress check dc dc-disc dc-check dc-verify dc-toolchain
# No built-in suffix rules: without this, `disc` could be built from disc.sh.
.SUFFIXES:

match:
	bash build.sh

setup:
	@test -n "$(GDI)" || { echo 'usage: make setup GDI="your disc.gdi"'; exit 1; }
	bash setup.sh "$(GDI)"

c:
	python3 tools/8-build/retcheck.py
	python3 tools/1-2-baseline/pointers.py
	python3 tools/1-2-baseline/symbolize.py build/sym
	python3 tools/1-2-baseline/movecheck.py
	python3 tools/8-build/mbuild.py

disc:
	@test -n "$(GDI)" || { echo 'usage: make disc GDI="your disc.gdi"'; exit 1; }
	$(MAKE) c
	rm -rf build/disc-cbuild
	python3 tools/8-build/disc_patch.py "$(GDI)" build/disc-cbuild 1ST_READ.BIN=build/mbuild/game.bin

shift:
	python3 tools/8-build/symbolize_asm_ptrs.py --out build/shift --kept tools/8-build/shift_kept.txt
	python3 tools/8-build/shift_verify.py --out build/shift --asm-override build/shift/obj --kept tools/8-build/shift_kept.txt --strict

shift-disc: shift
	@test -n "$(GDI)" || { echo 'usage: make shift-disc GDI="your disc.gdi"'; exit 1; }
	python3 tools/8-build/build_shifted_boot.py --shift 0x20 --out build/shift --gdi "$(GDI)" --disc-out build/disc-shifted

progress:
	python3 tools/progress.py

check:
	python3 tools/check.py $(CHECK_FLAGS)

# dc/Makefile takes GDI, SH_ELF, SH4ZAM, JOBS, RETAIL_UNITS and VERIFY_FLAGS from the command line as they are.
JOBS ?= 4
DC_MAKE = $(MAKE) -f dc/Makefile --no-print-directory $(if $(filter -j%,$(MAKEFLAGS)),,-j$(JOBS))

dc:
	$(DC_MAKE) dc-bin

dc-disc:
	@test -f "$(GDI)" || { echo 'usage: make dc-disc GDI="your disc.gdi"'; exit 1; }
	$(DC_MAKE) $@

dc-check dc-verify:
	$(DC_MAKE) $@

dc-toolchain:
	$(DC_MAKE) toolchain
