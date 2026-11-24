#include "Gff4/Block.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

}

// FUNCTION: 0x0062A180
void* Gff4::Block::GetBlockDataChecked(unsigned int offset, unsigned int unused)
{
    if (offset + 4 <= this->size) {
        return GetBlockData(this, offset);
    }
    return 0;
}
