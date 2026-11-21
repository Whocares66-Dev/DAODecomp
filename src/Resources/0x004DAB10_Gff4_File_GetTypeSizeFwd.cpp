// Candidate for 0x004DAB10 Gff4::File::GetTypeSizeFwd.

#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

class File {
public:
    unsigned int GetTypeSize(TypeWord typeWord);
    unsigned int GetTypeSizeFwd(unsigned int typeWord);
};
}

// FUNCTION: 0x004DAB10
unsigned int Gff4::File::GetTypeSizeFwd(unsigned int typeWord) {
    return GetTypeSize(TypeWord(typeWord));
}
