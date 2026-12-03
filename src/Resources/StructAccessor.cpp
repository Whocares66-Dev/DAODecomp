#include "Data/StructAccessor.h"
class LocString;
namespace Gff4
{
class Block;
}

namespace TlkString
{
LocString __cdecl ReadFromStruct(Gff4::Block *block, unsigned int offset);
}

// From src/Resources/0x0062F0E0_Data_StructAccessor_ReadFieldNameSet.cpp
// FUNCTION: 0x0062F0E0
void *__cdecl Data::StructAccessor::ReadFieldNameSet(void *dst, void *accessor, int offset)
{
    volatile int flag = 0;
    reinterpret_cast<void *(__cdecl *)(void *, void *, int)>(&TlkString::ReadFromStruct)(dst, accessor, offset);
    return dst;
}
