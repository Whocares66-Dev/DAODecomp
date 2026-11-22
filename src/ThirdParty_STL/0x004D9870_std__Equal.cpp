#include <vector>
#include <algorithm>
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
namespace Gff4 { bool __cdecl operator==(const Field&, const Field&); }
// FUNCTION: 0x004D9870 std::_Equal
template bool std::_Equal(Gff4::Field*, Gff4::Field*, std::vector<Gff4::Field>::iterator, std::random_access_iterator_tag, std::_Range_checked_iterator_tag);
