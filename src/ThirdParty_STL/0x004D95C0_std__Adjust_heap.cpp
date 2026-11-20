#include <algorithm>
namespace Gff4 { struct Field { int data[3]; }; }
typedef bool (__cdecl *FieldPred)(const Gff4::Field&, const Gff4::Field&);
// FUNCTION: 0x004D95C0 std::_Adjust_heap
template void std::_Adjust_heap(Gff4::Field*, int, int, Gff4::Field, FieldPred);
