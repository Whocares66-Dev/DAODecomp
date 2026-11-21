#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
namespace Gff4 {


class File {
public:
    unsigned int GetTypeAlignment(TypeWord typeWord);
    unsigned int GetTypeAlignmentFwd(TypeWord typeWord);
};
}

// FUNCTION: 0x004DAAF0
unsigned int Gff4::File::GetTypeAlignmentFwd(TypeWord typeWord) {
    return GetTypeAlignment(typeWord);
}
