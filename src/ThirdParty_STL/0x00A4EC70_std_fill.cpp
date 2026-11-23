#include "Gff4/StructReader.h"
// Candidate for 0x00A4EC70 std::fill<?*,?>. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

#include <algorithm>
#include "Elem16.h"  // verified class header (tools/adopt.py)
#include "Gff4/ListReader.h"

// FUNCTION: 0x00A4EC70 std::fill<?*,?>
template void std::fill<Gff4::StructReader*, Gff4::StructReader>(Gff4::StructReader*, Gff4::StructReader*, const Gff4::StructReader&);
