#include "Gff4/BlockRef.h"
#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Block.h"
#include "Gff4/File.h"
namespace Gff4 {








}

// FUNCTION: 0x0067BAD0
void Gff4::BlockRef::SetListElementDword(int index, int* value)
{
    Gff4::Block* child = 0;
    if (block->FindChild(unk4, &child)) {
        unsigned int size = block->file->GetTypeSizeFwd(Gff4::TypeWord(offset));
        child->WriteUint32(size * index + 4, (unsigned int*)value);
    }
}
