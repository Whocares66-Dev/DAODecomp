#include "Gff4/ValueRef.h"
#include "ECBase/ECString.h"
#include <string.h>

namespace Gff4
{
struct ValueBlock
{
    union {
        char bytes[1];
        struct
        {
            int header[6];
            int base; // +0x18
        };
    };
};
} // namespace Gff4

namespace Gff4
{
ECBase::ECString __cdecl ReadStringAt(void *base, unsigned int offset);
}

// From src/Resources/0x00702E20_Gff4_ValueRef_ReadDword.cpp
// FUNCTION: 0x00702E20
namespace Gff4
{
unsigned int ValueRef::ReadDword()
{
    unsigned int value;
    memcpy(&value, block->bytes + block->base + offset, sizeof(value));
    return value;
}
} // namespace Gff4

// From src/Resources/0x00702E30_Gff4_ValueRef_ReadString.cpp
// FUNCTION: 0x00702E30
namespace Gff4
{
ECBase::ECString ValueRef::ReadString()
{
    return ReadStringAt(block->bytes + block->base, offset);
}
} // namespace Gff4
