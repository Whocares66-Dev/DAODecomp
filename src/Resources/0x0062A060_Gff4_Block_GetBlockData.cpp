#include "Gff4/Block.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

}

// FUNCTION: 0x0062A060
void* __cdecl Gff4::Block::GetBlockData(void* file, unsigned int offset)
{
    Gff4::Block* block = (Gff4::Block*)file;
    void* child = 0;
    if (block->FindChild(offset, &child)) {
        return (char*)((Gff4::Block*)child)->data + 4;
    }
    return 0;
}
