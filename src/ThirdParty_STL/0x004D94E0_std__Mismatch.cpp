#include <algorithm>
#include <utility>
namespace Gff4 {
struct Field { unsigned a, b, c; bool __cdecl operator==(const Field& other) const; };
}
// FUNCTION: 0x004D94E0 std::_Mismatch<Gff4::Field *,Gff4::Field *>
template std::pair<Gff4::Field*, Gff4::Field*> std::_Mismatch(Gff4::Field*, Gff4::Field*, Gff4::Field*, std::random_access_iterator_tag, std::_Range_checked_iterator_tag);
