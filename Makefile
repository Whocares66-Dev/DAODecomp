# DAODecomp build, verification, and quality Makefile (Windows / MSVC8 + Python)
# Usage:
#   make build               Incremental compile of all src/ units (plain set)
#   make link                Whole-program measuring link (plain set -> build/link/plain/measure.exe)
#   make all                 build + link
#   make third-party         Build open-source third-party .libs (zlib, libjpeg, expat, tinyxml, ezlcd, nxustream2)
#   make lint                Run hygiene, secret, hack, and stand-in checks (tools/lint.py)
#   make status              Show unit counts, worklist progress, and latest measuring link metrics
#   make check FILE=...      Run daocheck.py on one .cpp file
#   make classcheck FILE=... Run classcheck.py (bytes + vftables + RTTI + sizeof) on a consolidated class .cpp
#   make format FILE=...     Byte-safe clang-format on FILE (verifies 0 byte diffs via daocheck.py)
#   make packet ADDR=0x...   Generate decomp packet in scratch/<ADDR>/
#   make next                List easiest open decomp candidates

PYTHON = python
JOBS   = 16

all: build link

build:
	$(PYTHON) tools/link/build_objs.py --set plain --jobs $(JOBS)

link:
	$(PYTHON) tools/link/measure_link.py plain --jobs $(JOBS)

third-party:
	$(PYTHON) tools/third_party/build.py

lint:
	$(PYTHON) tools/lint.py

lint-strict:
	$(PYTHON) tools/lint.py --strict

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

packet:
	$(PYTHON) tools/packet.py $(ADDR)

next:
	$(PYTHON) tools/next.py --n 20 --min 20 --max 350

header-gate:
	$(PYTHON) tools/header_gate.py
