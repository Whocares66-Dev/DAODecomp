#ifndef WIN32
#define WIN32
#endif
#include "Physics/MemoryStreamAdapters.h"
#include "Physics/MemoryStream.h"

// FUNCTION: 0x0082FF70
Physics::MemoryStream *Physics::MemoryStream::storeByte(unsigned char value)
{
    buffer->storeByte(value);
    return this;
}

// FUNCTION: 0x0082FF90
Physics::MemoryStream *Physics::MemoryStream::storeWord(NxU16 value)
{
    buffer->storeWord(value);
    return this;
}

// FUNCTION: 0x0082FFB0
Physics::MemoryStream *Physics::MemoryStream::storeDword(int value)
{
    buffer->storeDword(value);
    return this;
}

// FUNCTION: 0x0082FFD0
Physics::MemoryStream *Physics::MemoryStream::storeFloat(float v)
{
    buffer->storeFloat(v);
    return this;
}

// FUNCTION: 0x0082FFF0
Physics::MemoryStream *Physics::MemoryStream::storeDouble(double value)
{
    buffer->storeDouble(value);
    return this;
}

// FUNCTION: 0x00830010
Physics::MemoryStream *Physics::MemoryStream::storeBuffer(const void *source, unsigned int size)
{
    buffer->storeBuffer(source, size);
    return this;
}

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

// FUNCTION: 0x00830090
Physics::MemoryStream::MemoryStream() : buffer(new Physics::MemoryWriteStream())
{
}

// FUNCTION: 0x00830100
Physics::MemoryStream::~MemoryStream()
{
    delete buffer;
}

// FUNCTION: 0x00830160
Physics::MemoryReadStream Physics::MemoryStream::MakeReadStream()
{
    return Physics::MemoryReadStream(buffer->buffer, buffer->length);
}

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
