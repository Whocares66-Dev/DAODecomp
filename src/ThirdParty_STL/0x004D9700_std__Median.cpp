#include <algorithm>
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

struct File { struct FieldLess { int unk0; bool operator()(const Field&, const Field&) const; }; };
}
// Sorts the median among the supplied field range.
// FUNCTION: 0x004D9700 std::_Median
template void std::_Median(Gff4::Field*, Gff4::Field*, Gff4::Field*, Gff4::File::FieldLess);
