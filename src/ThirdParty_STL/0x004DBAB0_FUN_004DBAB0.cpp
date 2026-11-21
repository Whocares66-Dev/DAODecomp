#include <algorithm>
#include "Gff4/Field.h"
namespace Gff4 { struct File { bool FieldLess(void*, void*); struct FieldLessPred { File* file; bool operator()(const Field& a, const Field& b) const { return file->FieldLess((void*)&a, (void*)&b); } }; }; }
// Partitions a field range around its median.
// FUNCTION: 0x004DBAB0 std::_Unguarded_partition
template std::pair<Gff4::Field*, Gff4::Field*> std::_Unguarded_partition(Gff4::Field*, Gff4::Field*, Gff4::File::FieldLessPred);
