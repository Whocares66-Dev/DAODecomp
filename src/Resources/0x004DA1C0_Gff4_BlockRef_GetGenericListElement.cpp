#include "Gff4/BlockRef.h"
#include "Gff4/Block.h"  // verified class header (tools/adopt.py)
namespace Gff4 {




}

// FUNCTION: 0x004DA1C0
void* Gff4::BlockRef::GetGenericListElement(void* out, unsigned int index)
{
    Gff4::Block* found = 0;
    bool ok = block->FindChild(unk4, &found);
    unsigned int* dst = (unsigned int*)out;
    if (ok) {
        dst[0] = (unsigned int)found;
        dst[1] = index * 8 + 4;
        return out;
    }
    dst[0] = 0;
    return out;
}
