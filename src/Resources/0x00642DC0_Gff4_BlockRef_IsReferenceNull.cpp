#include "Gff4/BlockRef.h"
#include "Gff4/Block.h"  // verified class header (tools/adopt.py)
namespace Gff4 {




}

// FUNCTION: 0x00642DC0
bool Gff4::BlockRef::IsReferenceNull()
{
    Gff4::Block* local = 0;
    bool r = block->FindChild(unk4, &local);
    return !r;
}
