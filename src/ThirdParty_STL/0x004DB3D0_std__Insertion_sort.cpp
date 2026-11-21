#include <algorithm>
namespace Gff4 {
struct Field { int data[3]; };
class File { public: bool FieldLess(void*, void*); };
struct FieldLess { File* file; bool operator()(const Field& a, const Field& b) const { return file->FieldLess((void*)&a, (void*)&b); } };
}
// FUNCTION: 0x004DB3D0 std::_Insertion_sort
void (*force_it)(Gff4::Field*, Gff4::Field*, Gff4::FieldLess) = &std::_Insertion_sort<Gff4::Field*, Gff4::FieldLess>;
