#include <vector>
#include <algorithm>
namespace Gff4 { struct Field { unsigned a,b,c; bool __cdecl operator==(const Field&) const; }; }
// FUNCTION: 0x004D9870 std::_Equal
template bool std::_Equal(Gff4::Field*, Gff4::Field*, std::vector<Gff4::Field>::iterator, std::random_access_iterator_tag, std::_Range_checked_iterator_tag);
