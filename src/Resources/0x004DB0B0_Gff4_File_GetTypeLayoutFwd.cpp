#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

class File {
public:
    bool GetTypeLayoutFwd(unsigned int typeWord, unsigned int count, unsigned int offset, unsigned int* outSize, unsigned int* outPadded, unsigned int* outAlign);
};
bool __stdcall GetTypeLayout(void* file, TypeWord typeWord, unsigned int count, unsigned int offset, unsigned int* outSize, unsigned int* outPadded, unsigned int* outAlign);
}

// FUNCTION: 0x004DB0B0
bool Gff4::File::GetTypeLayoutFwd(unsigned int typeWord, unsigned int count, unsigned int offset, unsigned int* outSize, unsigned int* outPadded, unsigned int* outAlign) {
    return GetTypeLayout(this, TypeWord(typeWord), count, offset, outSize, outPadded, outAlign);
}
