// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_00436AA0.h"
#include <string.h>

static __forceinline void ReadBigEndian16(Fesl::ByteStream *stream, __int64 &value)
{
    const unsigned &start = stream->position;
    if (start + 2 > stream->capacity)
    {
        stream->error = -1004;
        return;
    }
    const unsigned char *data = stream->data;
    if (stream->error == 0)
    {
        value = static_cast<__int64>(data[stream->position++]) << 8;
        value |= data[stream->position++];
    }
}

static __forceinline void ReadBigEndian32(Fesl::ByteStream *stream, __int64 &value)
{
    const unsigned &start = stream->position;
    if (start + 4 > stream->capacity)
    {
        stream->error = -1004;
        return;
    }
    const unsigned char *data = stream->data;
    if (stream->error == 0)
    {
        value = static_cast<__int64>(data[stream->position++]) << 24;
        value |= static_cast<__int64>(data[stream->position++]) << 16;
        value |= static_cast<__int64>(data[stream->position++]) << 8;
        value |= data[stream->position++];
    }
}

// FUNCTION: 0x00436A50
void Fesl::ByteStream::ReadBytes(void *out, unsigned size)
{
    if (!size)
        return;
    if (position + size > capacity)
    {
        error = -1004;
        return;
    }
    memcpy(out, data + position, size);
    position += size;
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
    ReadBigEndian16(stream, value);
    *out = static_cast<unsigned short>(value);
}

// FUNCTION: 0x00436B80
void Fesl::TagArchive::ReadUInt32(unsigned *out)
{
    __int64 value = 0;
    ReadBigEndian32(stream, value);
    *out = static_cast<unsigned>(value);
}

// Tagged signed values use a bias of 2^31. The archive stores the low 32 bits.
// FUNCTION: 0x00436C50
void Fesl::TagArchive::ReadTaggedInt32(int *out)
{
    __int64 value = 0;
    ReadBigEndian32(stream, value);
    if (value >= 0x80000000ui64)
    {
        *out = static_cast<int>(value - 0x80000000ui64);
        return;
    }
    *out = static_cast<int>(value + 0x80000000ui64);
}

// FUNCTION: 0x00436D30
void Fesl::TagArchive::FUN_00436D30(const char *text, unsigned length)
{
    const unsigned savedCapacity = stream->capacity;
    const unsigned savedPosition = stream->position;
    const int size = length;
    if (size < 0)
        stream->Write(size + 0x80000000u, 4);
    else
        stream->Write(static_cast<__int64>(size) + 0x80000000i64, 4);
    stream->WriteBytes(text, size);
    if (stream->error)
    {
        if (savedPosition > static_cast<unsigned>(stream->writtenSize))
            stream->error = -1002;
        else
            stream->position = savedPosition;
        if (savedCapacity > static_cast<unsigned>(stream->writtenSize))
            stream->error = -1002;
        else
            stream->capacity = savedCapacity;
    }
}

// String lengths are encoded with the same bias as signed integers.
static inline unsigned ReadLength(Fesl::TagArchive *archive)
{
    int length = 0;
    archive->ReadTaggedInt32(&length);
    return length;
}

// FUNCTION: 0x00436DE0
void Fesl::TagArchive::ReadString(char *out, int size)
{
    const unsigned length = ReadLength(this);
    ByteStream *source = stream;
    if (source->position + length > source->capacity)
    {
        source->error = -1004;
        return;
    }
    int count = length;
    if (length > 0)
        source->ReadBytes(out, length);
    if (count >= size)
        count = size;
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
