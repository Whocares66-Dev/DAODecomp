#include <algorithm>
namespace Gff4 { struct Field { int a,b,c; }; namespace FlatFile { struct FieldAlignmentGreater { bool operator()(const Field&, const Field&) const; }; } }
void __cdecl FUN_00A2A900(Gff4::Field*, int, int, Gff4::Field, Gff4::FlatFile::FieldAlignmentGreater);
void instantiate(Gff4::Field* first, Gff4::Field* last, Gff4::FlatFile::FieldAlignmentGreater pred) {
    std::_Make_heap(first, last, pred, (int*)0, (Gff4::Field*)0);
}
// FUNCTION: 0x00A2AE20 std::_Make_heap<Gff4::Field *,Gff4::FlatFile::FieldAlignmentGreater,Gff4::Field,int>
template void __cdecl std::_Make_heap<Gff4::Field*, int, Gff4::Field, Gff4::FlatFile::FieldAlignmentGreater>(Gff4::Field*, Gff4::Field*, Gff4::FlatFile::FieldAlignmentGreater, int*, Gff4::Field*);
