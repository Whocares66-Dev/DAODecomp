// Candidate for 0x00A4EC70 std::fill<?*,?>. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

#include <algorithm>

struct Elem16 { int a, b, c, d; };  // 16 bytes, copied by assignment (four dword moves)

// FUNCTION: 0x00A4EC70 std::fill<?*,?>
template void std::fill<Elem16*, Elem16>(Elem16*, Elem16*, const Elem16&);
