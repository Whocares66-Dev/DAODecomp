# DAODecomp build, verification, and developer Makefile
# Compatible with both VC8 NMAKE (C:\toolchains\msvc8\VC\Bin\nmake.exe) and GNU make.
#
# Common build targets:
#   nmake / make                  Build all objects, measurements, and build/custom-exe/DAOrigins.exe
#   nmake full                    Build third-party static libs + custom DAOrigins.exe
#   nmake third-party             Build all third-party .libs (zlib, libjpeg, expat, tinyxml, nxustream2, ezlcd)
#   nmake toolchain               Fetch & unpack toolchain extras (KB971090 CRT, PhysX 2.8.1, PSDK 2003 SP1)
#   nmake objs                    Incremental compile of all src/ units (plain set)
#   nmake link                    Whole-program measuring link (build/link/plain/measure.exe)
#   nmake extract                 Refresh objects + link/coverage/data measurements for custom_exe
#   nmake exe                     Build & audit drop-in executable (build/custom-exe/DAOrigins.exe)
#   nmake final-link              Run final_link.py layout check (build/final/DragonAge.exe)
#
# Verification & quality targets:
#   nmake gate                    Run all 9 verification gates (tools/link/gate_all.py)
#   nmake lint                    Run hygiene, secret, hack, and stand-in checks (tools/lint.py --strict)
#   nmake ruff                    Lint and format-check Python tools with ruff
#   nmake ruff-format             Format Python tools with ruff
#   nmake name-splits             Check measuring-link name splits against dev/name-splits-baseline.json
#   nmake codegate                Check compiler-produced code & exe-fill against dev/codegate-baseline.json
#   nmake layoutgate              Check class layouts, vftables, and init order against dev/layoutgate-baseline.json
#   nmake header-gate BASE=HEAD~1 Check header changes between BASE and HEAD
#   nmake status                  Show project unit, worklist, and measuring-link metrics
#
# Per-file developer targets:
#   nmake check FILE=src/...      Byte-compare one .cpp against DAOrigins.exe (tools/daocheck.py)
#   nmake classcheck FILE=src/... Verify bytes + vftables + RTTI + sizeof (tools/classcheck.py)
#   nmake format FILE=src/...     Byte-safe clang-format on FILE
#   nmake format-check FILE=...   Verify FILE matches .clang-format
#   nmake tidy FILE=src/...       Run clang-tidy against VC8 SDK headers
#   nmake packet ADDR=0x...       Generate decomp packet in scratch/<ADDR>/
#   nmake next                    List open engine functions
#
# Options (override on command line, e.g. nmake JOBS=8):
#   PYTHON=python                 Python 3.11+ interpreter
#   JOBS=12                       Parallel worker count
#   IMAGE_ARG=                    Optional "--image <path-to-DAOrigins.exe>" (or set DAO_EXE env var)

PYTHON    = python
JOBS      = 12
IMAGE_ARG =
BASE      = HEAD~1
HEAD      = HEAD

.PHONY: all full help toolchain third-party objs build link extract custom-exe exe final-link \
        gate verify lint lint-strict ruff ruff-format name-splits codegate layoutgate header-gate status \
        check classcheck format format-check tidy packet next

all: exe

full: third-party exe

help:
	@echo DAODecomp build targets (use VC8 nmake or GNU make):
	@echo   all / exe     Build all objects, measurements, and build/custom-exe/DAOrigins.exe
	@echo   full          Build third-party .libs + custom DAOrigins.exe
	@echo   third-party   Build zlib, libjpeg, expat, tinyxml, nxustream2, and ezlcd .libs
	@echo   toolchain     Fetch toolchain extras (KB971090, PhysX 2.8.1, PSDK 2003 SP1)
	@echo   objs          Incremental compile of all src/ units (plain set)
	@echo   link          Whole-program measuring link (plain set)
	@echo   extract       Refresh plain objects + measuring link + coverage + data_compare
	@echo   final-link    Run final_link.py layout check
	@echo   gate          Run all 9 verification gates (tools/link/gate_all.py)
	@echo   lint          Run tools/lint.py --strict
	@echo   ruff          Lint and format-check Python tools with ruff
	@echo   ruff-format   Format Python tools with ruff
	@echo   name-splits   Check name splits baseline
	@echo   codegate      Check codegate baseline
	@echo   layoutgate    Check layoutgate baseline
	@echo   check         Byte-check one file (FILE=src/...)
	@echo   format        Byte-safe clang-format on one file (FILE=src/...)
	@echo   tidy          Run clang-tidy on one file (FILE=src/...)

toolchain:
	$(PYTHON) tools/third_party/fetch_toolchain_extras.py

third-party:
	$(PYTHON) tools/third_party/build.py
	$(PYTHON) tools/third_party/build_nxustream.py
	$(PYTHON) tools/third_party/build_ezlcd.py

objs:
	$(PYTHON) tools/link/build_objs.py --set plain --jobs $(JOBS)

build: objs

link:
	$(PYTHON) tools/link/measure_link.py plain --jobs $(JOBS)

extract:
	$(PYTHON) tools/custom_exe.py extract $(IMAGE_ARG) --jobs $(JOBS)

custom-exe:
	$(PYTHON) tools/custom_exe.py build --jobs $(JOBS)

exe: extract custom-exe

final-link:
	$(PYTHON) tools/link/final_link.py --force

gate:
	$(PYTHON) tools/link/gate_all.py --jobs $(JOBS)

verify: gate

lint:
	$(PYTHON) tools/lint.py --strict

lint-strict: lint

ruff:
	$(PYTHON) -m ruff check tools/
	$(PYTHON) -m ruff format --check tools/

ruff-format:
	$(PYTHON) -m ruff format tools/

name-splits:
	$(PYTHON) tools/link/name_splits.py --check

codegate:
	$(PYTHON) tools/link/codegate.py --check --jobs $(JOBS)

layoutgate:
	$(PYTHON) tools/link/layoutgate.py --check

header-gate:
	$(PYTHON) tools/header_gate.py . $(BASE) $(HEAD)

status:
	$(PYTHON) tools/lint.py --status

check:
	$(PYTHON) tools/daocheck.py $(FILE)

classcheck:
	$(PYTHON) tools/classcheck.py $(FILE)

format:
	$(PYTHON) tools/lint.py --format $(FILE)

format-check:
	$(PYTHON) tools/lint.py --format-check $(FILE)

tidy:
	$(PYTHON) tools/lint.py --tidy $(FILE)

packet:
	$(PYTHON) tools/packet.py $(ADDR)

next:
	$(PYTHON) tools/next.py --n 20 --min 20 --max 350
