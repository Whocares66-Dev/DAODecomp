#include "Gff4/BlockRef.h"
#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Block.h"
#include "Gff4/File.h"
namespace Gff4 {








}

// FUNCTION: 0x004DD940
void Gff4::BlockRef::NewStructBlock(unsigned int structType)
{
    unsigned int typeWord = structType | 0x40000000;
    void* pvVar1 = block->file->NewBlockFwd(TypeWord(typeWord), 0, 0);
    block->SetChild(unk4 + 4, pvVar1);
    structType = typeWord;
    block->WriteUint32(unk4, &structType);
}
