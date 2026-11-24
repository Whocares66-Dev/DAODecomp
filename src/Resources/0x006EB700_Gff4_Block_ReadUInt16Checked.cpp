#include "Gff4/Block.h"  // verified class header (tools/adopt.py)
namespace Gff4 {


unsigned short __cdecl ReadUInt16(void* block, unsigned int offset);
}

// FUNCTION: 0x006EB700
unsigned short Gff4::Block::ReadUInt16Checked(unsigned int offset, unsigned int unused)
{
    if (offset + 2 <= this->size) {
        return ReadUInt16(this, offset);
    }
    return 0;
}
