#include <algorithm>
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
namespace Gff4 {  }
typedef bool (__cdecl *FieldPred)(const Gff4::Field&, const Gff4::Field&);
// FUNCTION: 0x004D93C0 std::_Push_heap
template void std::_Push_heap(Gff4::Field*, int, int, Gff4::Field, FieldPred);
