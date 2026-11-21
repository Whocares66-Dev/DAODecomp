#include <algorithm>
namespace Gff4 { struct Field { int data[3]; }; }
typedef bool (__cdecl *Pred)(const Gff4::Field&, const Gff4::Field&);
// FUNCTION: 0x004DAB90 std::_Sort<Gff4::Field *,int,bool (__cdecl*)(Gff4::Field const &,Gff4::Field const &)>
template void std::_Sort(Gff4::Field*, Gff4::Field*, int, Pred);
