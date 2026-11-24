#include "Gff4/BlockRef.h"
#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
namespace Gff4 {



class File {
public:
    unsigned int GetTypeSizeFwd(TypeWord typeWord);
};

class Block {
public:
    File* file;   // +0
    bool FindChild(unsigned int offset, Block** child);
    float ReadFloatAt(unsigned int offset, TypeWord typeWord);
};


}

// FUNCTION: 0x00A5B2D0
float Gff4::BlockRef::GetListElementFloat(unsigned int index)
{
    Gff4::Block* child = 0;
    if (block->FindChild(unk4, &child)) {
        unsigned int size = block->file->GetTypeSizeFwd(TypeWord(offset));
        return child->ReadFloatAt(size * index + 4, TypeWord(offset));
    }
    return 0.0f;
}
