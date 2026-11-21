#include <algorithm>
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

struct FieldDesc;
class FlatFile {
public:
    bool FieldAlignmentGreater(const FieldDesc*, const FieldDesc*);
    struct FieldAlignmentGreaterPred {
        FlatFile* file;
        bool operator()(const Field& a, const Field& b) const {
            return file->FieldAlignmentGreater((const FieldDesc*)&a, (const FieldDesc*)&b);
        }
    };
};
}
// FUNCTION: 0x00A2A710 std::_Med3
template void std::_Med3(Gff4::Field*, Gff4::Field*, Gff4::Field*, Gff4::FlatFile::FieldAlignmentGreaterPred);
