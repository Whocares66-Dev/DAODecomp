#ifndef WIN32
#define WIN32
#endif
#include "Physics/MemoryStream.h"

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
    this->buffer.p->storeWord(value);
    return this;
}

// From src/Physics/0x0082FFB0_Physics_MemoryStream_storeDword.cpp
// FUNCTION: 0x0082FFB0
void *Physics::MemoryStream::storeDword(int value)
{
    buffer.p->storeDword(value);
    return this;
}

// From src/Physics/0x0082FFD0_Physics_MemoryStream_storeFloat.cpp
// FUNCTION: 0x0082FFD0
Physics::MemoryStream *Physics::MemoryStream::storeFloat(float v)
{
    buffer.p->storeFloat(v);
    return this;
}

// From src/Physics/0x0082FFF0_Physics_MemoryStream_storeDouble.cpp
// FUNCTION: 0x0082FFF0
Physics::MemoryStream *Physics::MemoryStream::storeDouble(double value)
{
    buffer.p->storeDouble(value);
    return this;
}

// From src/Physics/0x00830010_Physics_MemoryStream_storeBuffer.cpp
// FUNCTION: 0x00830010
Physics::MemoryStream *Physics::MemoryStream::storeBuffer(const void *source, unsigned int size)
{
    this->buffer.p->storeBuffer(source, size);
    return this;
}

// From src/Physics/0x00830030_Physics_MemoryStream_GetMemoryFootprint.cpp
// FUNCTION: 0x00830030
void Physics::MemoryStream::GetMemoryFootprint(int *bytesA, int *bytesB)
{
    int *a = bytesA;
    int *b = bytesB;
    *a = 0;
    *b = 0;
    *a = *a + 8;
    if (buffer.p != 0)
    {
        // The executable reloads the pointer before calling through the secondary
        // base.
        MemoryWriteStream *stream = *static_cast<MemoryWriteStream *volatile *>(&buffer.p);
        __assume(stream != 0);
        static_cast<Graphics::IMemoryFootprint *>(stream)->GetMemoryFootprint(reinterpret_cast<int *>(&bytesB),
                                                                              reinterpret_cast<int *>(&bytesA));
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
    if (result->buffer.p)
    {
        delete result->buffer.p;
        result->buffer.p = 0;
    }
    result->buffer.p = static_cast<MemoryWriteStream *>(buffer->Clone());
    return result;
}
