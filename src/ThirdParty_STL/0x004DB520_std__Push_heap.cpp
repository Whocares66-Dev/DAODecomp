#include <algorithm>
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

class File {
public:
    bool FieldLess(void*, void*);
};
}
struct FieldPredicate {
    Gff4::File* file;
    bool operator()(const Gff4::Field& a, const Gff4::Field& b) const { return file->FieldLess((void*)&a, (void*)&b); }
};
// FUNCTION: 0x004DB520 std::_Push_heap
template void std::_Push_heap(Gff4::Field*, int, int, Gff4::Field, FieldPredicate);
