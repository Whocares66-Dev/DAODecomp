// Candidate for 0x007028A0 Gff4::File::NewUInt32Value.

#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

class Block {
public:
    void WriteUint32(unsigned int offset, const unsigned int* value);
};
class File {
public:
    Block* NewBlockFwd(TypeWord typeWord, unsigned int count, void* data);
    void* NewUInt32Value(const unsigned int* value);
};
}

// FUNCTION: 0x007028A0
void* Gff4::File::NewUInt32Value(const unsigned int* value) {
    Block* block = NewBlockFwd(TypeWord(4), 0, 0);
    block->WriteUint32(0, value);
    return block;
}
