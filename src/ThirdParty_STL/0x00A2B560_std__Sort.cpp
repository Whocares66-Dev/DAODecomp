#include <algorithm>
namespace Gff4 {
struct Field { int data[3]; };
struct File { struct FieldAlignmentGreater { bool operator()(const Field&, const Field&) const; }; };
}
// FUNCTION: 0x00A2B560 std::_Sort<Gff4::Field*,int,Gff4::File::FieldAlignmentGreater>
template void std::_Sort(Gff4::Field*, Gff4::Field*, int, Gff4::File::FieldAlignmentGreater);
