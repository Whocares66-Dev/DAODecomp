#ifndef WIN32
#define WIN32
#endif
#include "Physics/MemoryReadStream.h"
#include "Physics/MemoryStream.h"
#include "Physics/MemoryWriteStream.h"

// From src/Physics/0x0082FF70_Physics_MemoryStream_storeByte.cpp
// FUNCTION: 0x0082FF70
Physics::MemoryStream *Physics::MemoryStream::storeByte(unsigned char value)
{
    buffer->storeByte(value);
    return this;
}

// From src/Physics/0x0082FF90_Physics_MemoryStream_storeWord.cpp
// FUNCTION: 0x0082FF90
Physics::MemoryStream *Physics::MemoryStream::storeWord(NxU16 value)
{
    buffer->storeWord(value);
    return this;
}

// From src/Physics/0x0082FFB0_Physics_MemoryStream_storeDword.cpp
// FUNCTION: 0x0082FFB0
Physics::MemoryStream *Physics::MemoryStream::storeDword(int value)
{
    buffer->storeDword(value);
    return this;
}

// From src/Physics/0x0082FFD0_Physics_MemoryStream_storeFloat.cpp
// FUNCTION: 0x0082FFD0
Physics::MemoryStream *Physics::MemoryStream::storeFloat(float v)
{
    buffer->storeFloat(v);
    return this;
}

// From src/Physics/0x0082FFF0_Physics_MemoryStream_storeDouble.cpp
// FUNCTION: 0x0082FFF0
Physics::MemoryStream *Physics::MemoryStream::storeDouble(double value)
{
    buffer->storeDouble(value);
    return this;
}

// From src/Physics/0x00830010_Physics_MemoryStream_storeBuffer.cpp
// FUNCTION: 0x00830010
Physics::MemoryStream *Physics::MemoryStream::storeBuffer(const void *source, unsigned int size)
{
    buffer->storeBuffer(source, size);
    return this;
}

// From src/Physics/0x00830030_Physics_MemoryStream_GetMemoryFootprint.cpp
// FUNCTION: 0x00830030
void Physics::MemoryStream::GetMemoryFootprint(int *bytesA, int *bytesB)
{
    *bytesA = 0;
    *bytesB = 0;
    *bytesA += sizeof(MemoryStream);
    if (buffer != 0)
    {
        int streamA, streamB;
        buffer->GetMemoryFootprint(&streamB, &streamA);
    }
}

// From src/Physics/0x00830090_Physics_MemoryStream_MemoryStream.cpp
// FUNCTION: 0x00830090
Physics::MemoryStream::MemoryStream() : buffer(new Physics::MemoryWriteStream())
{
}

// From src/Physics/0x00830100_Physics_MemoryStream_MemoryStream.cpp
// FUNCTION: 0x00830100
Physics::MemoryStream::~MemoryStream()
{
    delete buffer;
}

// From src/Physics/0x00830160_Physics_MemoryStream_MakeReadStream.cpp
// FUNCTION: 0x00830160
Physics::MemoryReadStream Physics::MemoryStream::MakeReadStream()
{
    return Physics::MemoryReadStream(buffer->buffer, buffer->length);
}

// From src/Physics/0x00830190_Physics_MemoryStream_Clone.cpp
// FUNCTION: 0x00830190
Physics::MemoryStream *Physics::MemoryStream::Clone()
{
    MemoryStream *result = new MemoryStream();
    if (result->buffer)
    {
        delete result->buffer;
        result->buffer = 0;
    }
    result->buffer = buffer->Clone();
    return result;
}

// FUNCTION: 0x00830220 Physics::MemoryStream::`scalar deleting destructor'
