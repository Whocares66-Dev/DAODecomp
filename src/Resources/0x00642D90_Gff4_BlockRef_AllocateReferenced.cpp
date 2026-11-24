#include "Gff4/BlockRef.h"
#include "Gff4/Block.h"
#include "Gff4/File.h"
namespace Gff4 {








}

// FUNCTION: 0x00642D90
void Gff4::BlockRef::AllocateReferenced()
{
    void* p = block->file->NewBlockFwd(TypeWord(offset), 0, 0);
    block->SetChild(unk4, p);
}
