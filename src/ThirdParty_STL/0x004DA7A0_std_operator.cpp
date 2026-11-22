#include <vector>
#include <algorithm>
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
namespace Gff4 { bool __cdecl operator==(const Field&, const Field&); }
// FUNCTION: 0x004DA7A0 std::operator==
template bool std::operator==(const std::vector<Gff4::Field>&, const std::vector<Gff4::Field>&);
