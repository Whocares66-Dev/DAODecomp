#include <algorithm>
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

struct File { struct FieldAlignmentGreater { bool operator()(const Field&, const Field&) const; }; };
}
// FUNCTION: 0x00A2B560 std::_Sort<Gff4::Field*,int,Gff4::File::FieldAlignmentGreater>
template void std::_Sort(Gff4::Field*, Gff4::Field*, int, Gff4::File::FieldAlignmentGreater);
