#include <vector>
#include <algorithm>
namespace Gff4 { struct Field { unsigned a,b,c; bool __cdecl operator==(const Field&) const; }; }
// FUNCTION: 0x004DA7A0 std::operator==
template bool std::operator==(const std::vector<Gff4::Field>&, const std::vector<Gff4::Field>&);
