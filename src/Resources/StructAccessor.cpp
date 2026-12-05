#include "PCH/ResourcesPCH.h"
#include "Data/StructAccessor.h"
#include "LocString.h"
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
LocString __cdecl Data::StructAccessor::ReadFieldNameSet(void *accessor, int offset)
{
    return TlkString::ReadFromStruct(static_cast<Gff4::Block *>(accessor), static_cast<unsigned int>(offset));
}
