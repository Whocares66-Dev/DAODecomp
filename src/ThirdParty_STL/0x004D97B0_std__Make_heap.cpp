#include <algorithm>
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)

namespace Gff4 {

}

typedef bool (__cdecl *FieldPred)(const Gff4::Field&, const Gff4::Field&);

// FUNCTION: 0x004D97B0 std::_Make_heap
template void std::_Make_heap(Gff4::Field*, Gff4::Field*, FieldPred, int*, Gff4::Field*);
