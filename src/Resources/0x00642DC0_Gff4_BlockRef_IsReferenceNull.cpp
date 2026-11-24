#include "Gff4/BlockRef.h"
namespace Gff4 {

class Block {
public:
    bool FindChild(unsigned int offset, void** child);
};


}

// FUNCTION: 0x00642DC0
bool Gff4::BlockRef::IsReferenceNull()
{
    void* local = 0;
    bool r = block->FindChild(unk4, &local);
    return !r;
}
