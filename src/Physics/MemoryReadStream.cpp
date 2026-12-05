#include "PCH/PhysicsPCH.h"
#include "Physics/MemoryStream.h"

#include <string.h>

namespace Physics
{

// FUNCTION: 0x0083A580
unsigned char MemoryReadStream::readByte() const
{
    const NxU8 *source = cursor;
    const NxU8 value = *source;
    cursor = source + 1;
    return value;
}

// FUNCTION: 0x0083A590
unsigned short MemoryReadStream::readWord() const
{
    const NxU16 *source = reinterpret_cast<const NxU16 *>(cursor);
    const NxU16 value = *source;
    cursor = reinterpret_cast<const NxU8 *>(source + 1);
    return value;
}

// FUNCTION: 0x0083A5A0
unsigned int MemoryReadStream::readDword() const
{
    const NxU32 *source = reinterpret_cast<const NxU32 *>(cursor);
    const NxU32 value = *source;
    cursor = reinterpret_cast<const NxU8 *>(source + 1);
    return value;
}

// FUNCTION: 0x0083A5B0
float MemoryReadStream::readFloat() const
{
    NxF32 value;
    memcpy(&value, cursor, sizeof(value));
    cursor += sizeof(value);
    return value;
}

// FUNCTION: 0x0083A5D0
double MemoryReadStream::readDouble() const
{
    NxF64 value;
    memcpy(&value, cursor, sizeof(value));
    cursor += sizeof(value);
    return value;
}

// FUNCTION: 0x0083A5F0
void MemoryReadStream::readBuffer(void *destination, NxU32 size) const
{
    memcpy(destination, cursor, size);
    cursor += size;
}

} // namespace Physics
