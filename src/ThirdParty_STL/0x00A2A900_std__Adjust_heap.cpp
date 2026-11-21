#include <algorithm>
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

struct FieldDesc;
class FlatFile { public: bool FieldAlignmentGreater(const FieldDesc*, const FieldDesc*); };
struct FieldAlignmentPredicate {
    FlatFile* file;
    bool operator()(const Field& a, const Field& b) const { return file->FieldAlignmentGreater((const FieldDesc*)&a, (const FieldDesc*)&b); }
};
}
// FUNCTION: 0x00A2A900 std::_Adjust_heap
template void std::_Adjust_heap(Gff4::Field*, int, int, Gff4::Field, Gff4::FieldAlignmentPredicate);
