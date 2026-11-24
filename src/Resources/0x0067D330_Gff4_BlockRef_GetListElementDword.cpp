#include "Gff4/BlockRef.h"
#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Block.h"
#include "Gff4/File.h"
namespace Gff4 {








}

// FUNCTION: 0x0067D330
unsigned int Gff4::BlockRef::GetListElementDword(int n)
{
    Gff4::Block* child = 0;
    if (block->FindChild(unk4, &child)) {
        unsigned int size = block->file->GetTypeSizeFwd(TypeWord(offset));
        return child->ReadUint32Checked(size * n + 4, TypeWord(offset));
    }
    return 0;
}
