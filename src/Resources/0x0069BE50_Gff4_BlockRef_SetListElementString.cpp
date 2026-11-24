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
    bool FindChild(unsigned int offset, void** child);
    void SetString(unsigned int field, void* text);
};


}

// FUNCTION: 0x0069BE50
void Gff4::BlockRef::SetListElementString(int index, void* str)
{
    Gff4::Block* child = 0;
    if (block->FindChild(unk4, (void**)&child)) {
        unsigned int size = block->file->GetTypeSizeFwd(TypeWord(offset));
        child->SetString(size * index + 4, str);
    }
}
