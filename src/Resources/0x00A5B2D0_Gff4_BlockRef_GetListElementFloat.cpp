#include "Gff4/BlockRef.h"
#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Block.h"
#include "Gff4/File.h"
namespace Gff4 {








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
