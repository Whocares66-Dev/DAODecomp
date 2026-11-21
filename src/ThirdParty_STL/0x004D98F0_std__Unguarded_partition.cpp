#include <algorithm>
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
namespace Gff4 {  }
typedef bool (__cdecl *Pred)(const Gff4::Field&, const Gff4::Field&);
// FUNCTION: 0x004D98F0 std::_Unguarded_partition
template std::pair<Gff4::Field*, Gff4::Field*> std::_Unguarded_partition(Gff4::Field*, Gff4::Field*, Pred);
