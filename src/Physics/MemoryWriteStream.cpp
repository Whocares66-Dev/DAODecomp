#ifndef WIN32
#define WIN32
#endif
#include "Physics/MemoryStreamAdapters.h"

#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxPhysics.h>
#include <PhysXLoader.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include <string.h>

namespace Physics
{

NxU8 MemoryWriteStream::readByte() const
{
    return 0;
}

NxU16 MemoryWriteStream::readWord() const
{
    return 0;
}

NxU32 MemoryWriteStream::readDword() const
{
    return 0;
}

NxF32 MemoryWriteStream::readFloat() const
{
    return 0.0f;
}

NxF64 MemoryWriteStream::readDouble() const
{
    return 0.0;
}

void MemoryWriteStream::readBuffer(void *, NxU32) const
{
}

// FUNCTION: 0x0083A2C0
NxStream &MemoryWriteStream::storeByte(NxU8 value)
{
    return storeBuffer(&value, sizeof(value));
}

// FUNCTION: 0x0083A2E0
NxStream &MemoryWriteStream::storeWord(NxU16 value)
{
    return storeBuffer(&value, sizeof(value));
}

// FUNCTION: 0x0083A300
NxStream &MemoryWriteStream::storeDword(NxU32 value)
{
    return storeBuffer(&value, sizeof(value));
}

// The linker folds this override into storeDword at 0x0083A300.
NxStream &MemoryWriteStream::storeFloat(NxF32 value)
{
    return storeBuffer(&value, sizeof(value));
}

// FUNCTION: 0x0083A320
NxStream &MemoryWriteStream::storeDouble(NxF64 value)
{
    return storeBuffer(&value, sizeof(value));
}

// FUNCTION: 0x0083A340
NxStream &MemoryWriteStream::storeBuffer(const void *source, NxU32 size)
{
    NxU32 needed = length + size;
    if (needed > capacity)
    {
        NxU32 newCapacity;
        if (capacity == 0)
        {
            if (size < 0x1000)
            {
                newCapacity = 0x1000;
            }
            else
            {
                newCapacity = size;
            }
        }
        else
        {
            newCapacity = needed + capacity;
        }
        capacity = newCapacity;
        NxU8 *newBuffer =
            static_cast<NxU8 *>(NxGetFoundationSDK()->getAllocator().malloc(capacity, NX_MEMORY_PERSISTENT));
        if (buffer != 0)
        {
            memcpy(newBuffer, buffer, length);
            NxGetFoundationSDK()->getAllocator().free(buffer);
            buffer = 0;
        }
        ++allocationCount;
        buffer = newBuffer;
    }
    memcpy(buffer + length, source, size);
    length += size;
    return *this;
}

// FUNCTION: 0x0083A3F0
MemoryWriteStream::MemoryWriteStream()
{
    buffer = 0;
    capacity = 0;
    length = 0;
    allocationCount = 0;
}

// FUNCTION: 0x0083A420 [thunk]:Physics::MemoryWriteStream::`vector deleting destructor'

// FUNCTION: 0x0083A440
MemoryWriteStream::~MemoryWriteStream()
{
    if (buffer != 0)
    {
        NxGetFoundationSDK()->getAllocator().free(buffer);
    }
}

// FUNCTION: 0x0083A4C0
MemoryWriteStream *MemoryWriteStream::Clone()
{
    MemoryWriteStream *copy = new MemoryWriteStream();
    copy->capacity = capacity;
    copy->length = length;
    copy->allocationCount = allocationCount;
    NxUserAllocator &allocator = NxGetFoundationSDK()->getAllocator();
    copy->buffer = static_cast<NxU8 *>(allocator.malloc(capacity, NX_MEMORY_PERSISTENT));
    memcpy(copy->buffer, buffer, length);
    return copy;
}

// FUNCTION: 0x0083A530
void MemoryWriteStream::GetMemoryFootprint(int *size, int *extra)
{
    *size = 0;
    *extra = 0;
    *size += sizeof(MemoryWriteStream);
    *size += capacity;
}

// FUNCTION: 0x0083A560 Physics::MemoryWriteStream::`scalar deleting destructor'

} // namespace Physics
