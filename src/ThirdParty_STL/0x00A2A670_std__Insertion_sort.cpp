#include <algorithm>
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

struct FieldDesc;
class FlatFile { public: bool FieldAlignmentGreater(const FieldDesc*, const FieldDesc*); };
struct Pred { FlatFile* file; bool operator()(const Field& a, const Field& b) const { return file->FieldAlignmentGreater((const FieldDesc*)&a, (const FieldDesc*)&b); } };
}
// FUNCTION: 0x00A2A670 std::_Insertion_sort
 template void std::_Insertion_sort(Gff4::Field*, Gff4::Field*, Gff4::Pred);
