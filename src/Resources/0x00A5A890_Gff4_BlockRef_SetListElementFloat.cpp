#include "Gff4/BlockRef.h"
#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
#include "Gff4/Block.h"  // verified class header (tools/adopt.py)
namespace Gff4 {





class File {
public:
    unsigned int GetTypeSizeFwd(TypeWord typeWord);
};




}

// FUNCTION: 0x00A5A890
void Gff4::BlockRef::SetListElementFloat(unsigned int index, float* value)
{
    Gff4::Block* child = 0;
    if (block->FindChild(unk4, &child)) {
        unsigned int size = block->file->GetTypeSizeFwd(Gff4::TypeWord(offset));
        Gff4::Field* f = (Gff4::Field*)child;
        f->StoreFloat(size * index + 4, value);
    }
}
