#include <algorithm>
namespace Gff4 {
struct Field { int unk0, unk4, unk8; };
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
