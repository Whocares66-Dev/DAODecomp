#include <algorithm>
#include "Gff4/Field.h"
namespace Gff4 { struct FieldDesc; struct FlatFile { bool FieldAlignmentGreater(const FieldDesc*, const FieldDesc*); struct FieldAlignmentGreaterPred { FlatFile* file; bool operator()(const Field& a, const Field& b) const { return file->FieldAlignmentGreater((const FieldDesc*)&a, (const FieldDesc*)&b); } }; }; }
// FUNCTION: 0x00A2AB60 std::_Unguarded_partition
template std::pair<Gff4::Field*, Gff4::Field*> std::_Unguarded_partition(Gff4::Field*, Gff4::Field*, Gff4::FlatFile::FieldAlignmentGreaterPred);
