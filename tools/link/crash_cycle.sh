#!/bin/bash
# Build the custom exe, keep a copy under build/tmp/builds/TAG, run it in the game folder under tools/exe_triage.py.
# usage: GAME_DIR=<folder with the game's DLLs (a copy, never the shipped bin folder)> tools/link/crash_cycle.sh TAG [RANGES]
# RANGES omitted: maximum source; "" none. TIMEOUT (seconds, default 60) bounds the run.
cd "$(dirname "$0")/../.."
: "${GAME_DIR:?set GAME_DIR}"
TAG=$1
if [ $# -ge 2 ]; then R=(--source-ranges "$2"); else R=(); fi
rm -f build/custom-exe/DAOrigins.exe
python tools/custom_exe.py build --jobs 4 "${R[@]}" > build/tmp/b_$TAG.log 2>&1
if [ ! -f build/custom-exe/DAOrigins.exe ]; then echo "$TAG BUILD-FAILED"; exit 0; fi
mkdir -p build/tmp/builds/$TAG
cp build/custom-exe/DAOrigins.exe build/custom-exe/DAOrigins.map build/custom-exe/addrmap.json build/custom-exe/audit.json build/tmp/builds/$TAG/
cp build/custom-exe/DAOrigins.exe "$GAME_DIR/DAOrigins_decomp.exe"
python tools/exe_triage.py --exe "$GAME_DIR/DAOrigins_decomp.exe" --map build/custom-exe/DAOrigins.map --cwd "$GAME_DIR" --timeout ${TIMEOUT:-60} > build/tmp/r_$TAG.log 2>&1
echo "$TAG $(grep -m1 UNHANDLED build/tmp/r_$TAG.log | cut -c1-140) | $(grep '^result' build/tmp/r_$TAG.log)"
