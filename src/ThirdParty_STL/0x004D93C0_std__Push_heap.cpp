#include <algorithm>
namespace Gff4 { struct Field { int a, b, c; }; }
typedef bool (__cdecl *FieldPred)(const Gff4::Field&, const Gff4::Field&);
// FUNCTION: 0x004D93C0 std::_Push_heap
template void std::_Push_heap(Gff4::Field*, int, int, Gff4::Field, FieldPred);
