#include "Gff4/Block.h"  // verified class header (tools/adopt.py)
namespace Data {
float __cdecl ReadFloatAtOffset(void* buffer, unsigned int offset);
}

namespace Gff4 {

}

// FUNCTION: 0x00630AE0
float Gff4::Block::ReadFloatAt(unsigned int offset, TypeWord typeWord)
{
    if (offset + 4 <= this->size) {
        return Data::ReadFloatAtOffset(this, offset);
    }
    return 0.0f;
}
