#include <algorithm>
namespace Gff4 { struct Field { int a, b, c; }; }
typedef bool (__cdecl *FieldPred)(const Gff4::Field&, const Gff4::Field&);
// FUNCTION: 0x004D9520 std::_Med3
template void std::_Med3(Gff4::Field*, Gff4::Field*, Gff4::Field*, FieldPred);
