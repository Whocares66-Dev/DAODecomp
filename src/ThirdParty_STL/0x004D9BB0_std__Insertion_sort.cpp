#include <algorithm>
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
namespace Gff4 {  }
typedef bool (__cdecl *Pred)(const Gff4::Field&, const Gff4::Field&);
// FUNCTION: 0x004D9BB0 std::_Insertion_sort
template void std::_Insertion_sort(Gff4::Field*, Gff4::Field*, Pred);
