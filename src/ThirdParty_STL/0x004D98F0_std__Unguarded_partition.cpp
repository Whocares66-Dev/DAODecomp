#include <algorithm>
namespace Gff4 { struct Field { int a, b, c; }; }
typedef bool (__cdecl *Pred)(const Gff4::Field&, const Gff4::Field&);
// FUNCTION: 0x004D98F0 std::_Unguarded_partition
template std::pair<Gff4::Field*, Gff4::Field*> std::_Unguarded_partition(Gff4::Field*, Gff4::Field*, Pred);
