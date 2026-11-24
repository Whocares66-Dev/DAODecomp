#include "Gff4/BlockRef.h"
namespace Gff4 {

class Block {
public:
    bool FindChild(unsigned int offset, void** child);
};


}

// FUNCTION: 0x004DA1C0
void* Gff4::BlockRef::GetGenericListElement(void* out, unsigned int index)
{
    void* found = 0;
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
