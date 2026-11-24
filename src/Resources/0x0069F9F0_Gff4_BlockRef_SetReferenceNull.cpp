#include "Gff4/BlockRef.h"
namespace Gff4 {

class Block {
public:
    void FUN_004DC680(unsigned int v);
};


}

// FUNCTION: 0x0069F9F0
void Gff4::BlockRef::SetReferenceNull()
{
    block->FUN_004DC680(unk4);
}
