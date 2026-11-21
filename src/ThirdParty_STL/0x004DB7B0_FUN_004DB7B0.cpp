#include <algorithm>
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

class File {
public:
    bool FieldLess(void*, void*);
    struct FieldLess {
        File* file;
        bool operator()(Field& a, Field& b) { return file->FieldLess(&a, &b); }
    };
};
}
// FUNCTION: 0x004DB7B0 std::_Adjust_heap
template void std::_Adjust_heap(Gff4::Field*, int, int, Gff4::Field, struct Gff4::File::FieldLess);
