#include "Gff4/Block.h"  // verified class header (tools/adopt.py)
namespace Gff4 {


unsigned int __cdecl ReadUint32(void* block, unsigned int offset);
}

// FUNCTION: 0x00479A90
unsigned int Gff4::Block::ReadUint32Checked(unsigned int offset, TypeWord typeWord)
{
    if (offset + 4 <= this->size) {
        return ReadUint32(this, offset);
    }
    return 0;
}
