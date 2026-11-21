#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

class File {
public:
    void* NewBlock(File* self, TypeWord typeWord, unsigned int count, void* data);
    void* NewBlockFwd(unsigned int typeWord, unsigned int count, void* data);
};
}

// FUNCTION: 0x004DB0E0
void* Gff4::File::NewBlockFwd(unsigned int typeWord, unsigned int count, void* data) {
    return NewBlock(this, TypeWord(typeWord), count, data);
}
