#include <algorithm>
namespace Gff4 {
struct Field { int unk0, unk4, unk8; };
struct File { struct FieldLess { int unk0; bool operator()(const Field&, const Field&) const; }; };
}
// Sorts the median among the supplied field range.
// FUNCTION: 0x004D9700 std::_Median
template void std::_Median(Gff4::Field*, Gff4::Field*, Gff4::Field*, Gff4::File::FieldLess);
