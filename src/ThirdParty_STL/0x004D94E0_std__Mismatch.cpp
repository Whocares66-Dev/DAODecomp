#include <algorithm>
#include <utility>
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
namespace Gff4 {
bool __cdecl operator==(const Field& a, const Field& b);
}
// FUNCTION: 0x004D94E0 std::_Mismatch<Gff4::Field *,Gff4::Field *>
template std::pair<Gff4::Field*, Gff4::Field*> std::_Mismatch(Gff4::Field*, Gff4::Field*, Gff4::Field*, std::random_access_iterator_tag, std::_Range_checked_iterator_tag);
