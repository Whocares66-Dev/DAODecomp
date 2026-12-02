#include "Gff4/ValueRef.h"

namespace Gff4
{
struct ValueBlock
{
    int pad0[6];
    int base; // +0x18
};
} // namespace Gff4

namespace Gff4
{
void *__cdecl ReadStringAt(void *out, void *base, unsigned int offset);
}

// From src/Resources/0x00456B80_Gff4_ValueRef_ReadFloat.cpp
// FUNCTION: 0x00456B80
namespace Gff4
{
float ValueRef::ReadFloat()
{
    return *(float *)(reinterpret_cast<char *>(block) + block->base + offset);
}
} // namespace Gff4

// From src/Resources/0x00456B90_Gff4_ValueRef_ReadVector4.cpp
// FUNCTION: 0x00456B90
namespace Gff4
{
Math::Vector4f ValueRef::ReadVector4()
{
    return *(Math::Vector4f *)(reinterpret_cast<char *>(block) + block->base + offset);
}
} // namespace Gff4

// From src/Resources/0x00702E20_Gff4_ValueRef_ReadDword.cpp
// FUNCTION: 0x00702E20
namespace Gff4
{
unsigned int ValueRef::ReadDword()
{
    return *(unsigned int *)(reinterpret_cast<char *>(block) + block->base + offset);
}
} // namespace Gff4

// From src/Resources/0x00702E30_Gff4_ValueRef_ReadString.cpp
// FUNCTION: 0x00702E30
namespace Gff4
{
void *ValueRef::ReadString(void *outWString)
{
    volatile int tmp = 0;
    ReadStringAt(outWString, (char *)block + block->base, offset);
    return outWString;
}
} // namespace Gff4
