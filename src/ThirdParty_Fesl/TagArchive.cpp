// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_00436AA0.h"
#include <string.h>

static __forceinline void ReadValue(Fesl::ByteStream *b, __int64 &value)
{
    if (*(volatile unsigned *)&b->position + 2 > b->capacity)
    {
        b->error = -1004;
        return;
    }
    unsigned char *data = b->data;
    if (b->error == 0)
    {
        value = (__int64)data[b->position++] << 8;
        value |= data[b->position++];
    }
}

template <class Stream> static __forceinline void ReadBigEndian32(Stream *b, __int64 &value)
{
    if (*(volatile unsigned *)&b->position + 4 > b->capacity)
    {
        b->error = -1004;
        return;
    }
    unsigned char *data = b->data;
    if (b->error == 0)
    {
        value = (__int64)data[b->position++] << 24;
        value |= (__int64)data[b->position++] << 16;
        value |= (__int64)data[b->position++] << 8;
        value |= data[b->position++];
    }
}

// FUNCTION: 0x00436A50
void Fesl::ByteStream::ReadBytes(void *out, unsigned size)
{
    if (size != 0)
    {
        if (position + size > capacity)
        {
            error = -1004;
            return;
        }
        memcpy(out, data + position, size);
        position += size;
    }
}

// FUNCTION: 0x00436AA0
void Fesl::TagArchive::WriteUInt16(unsigned short value)
{
    stream->Write(value, 2);
}

// FUNCTION: 0x00436AC0
void Fesl::TagArchive::WriteUInt32(unsigned value)
{
    stream->Write(value, 4);
}

// Reads a big-endian two-byte value from the buffer.
// FUNCTION: 0x00436AE0
void Fesl::TagArchive::ReadUInt16(unsigned short *out)
{
    __int64 value = 0;
    ReadValue(stream, value);
    *out = (unsigned short)value;
}

// FUNCTION: 0x00436B80
void Fesl::TagArchive::ReadUInt32(unsigned *out)
{
    __int64 value = 0;
    ReadBigEndian32(stream, value);
    *out = (unsigned)value;
}

// FUNCTION: 0x00436C50
void Fesl::TagArchive::ReadTaggedInt32(int *out)
{
    __int64 value = 0;
    ByteStream *b = stream;
    if (*(volatile unsigned *)&b->position + 4 > b->capacity)
        b->error = -1004;
    else
    {
        unsigned char *data = b->data;
        if (!b->error)
        {
            value = (__int64)data[b->position++] << 24;
            value |= (__int64)data[b->position++] << 16;
            value |= (__int64)data[b->position++] << 8;
            value |= (__int64)data[b->position++];
        }
    }
    if ((unsigned __int64)value >= 0x80000000ui64)
    {
        *out = (int)(value - 0x80000000ui64);
        return;
    }
    *out = (int)(value + 0x80000000ui64);
}

// FUNCTION: 0x00436D30
void Fesl::TagArchive::FUN_00436D30(const char *text, unsigned length)
{
    unsigned savedCapacity = stream->capacity;
    unsigned savedPosition = stream->position;
    int size = length;
    if (size < 0)
        stream->Write((unsigned)(size + 0x80000000u), 4);
    else
        stream->Write((__int64)size + 0x80000000i64, 4);
    stream->WriteBytes(text, size);
    if (stream->error)
    {
        if (savedPosition > (unsigned)stream->writtenSize)
            stream->error = -1002;
        else
            stream->position = savedPosition;
        if (savedCapacity > (unsigned)stream->writtenSize)
            stream->error = -1002;
        else
            stream->capacity = savedCapacity;
    }
}

// Reads a length prefix (0x00436C50) for the text readers.
static __forceinline unsigned ReadLength(Fesl::TagArchive *archive)
{
    int length = 0;
    archive->ReadTaggedInt32(&length);
    return length;
}

// FUNCTION: 0x00436DE0
void Fesl::TagArchive::ReadString(char *out, int size)
{
    unsigned length = ReadLength(this);
    ByteStream *source = stream;
    if (source->position + length > source->capacity)
    {
        source->error = -1004;
        return;
    }
    unsigned count = length;
    if (length > 0)
    {
        source->ReadBytes(out, length);
    }
    if ((int)count >= size)
    {
        count = size;
    }
    out[count] = 0;
}

// Passes a string and its length to the underlying operation.
// FUNCTION: 0x00436E40
void Fesl::TagArchive::WriteString(const char *s)
{
    if (!s)
    {
        FUN_00436D30(s, 0);
        return;
    }
    FUN_00436D30(s, strlen(s));
}
