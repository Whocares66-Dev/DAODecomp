#include "DADM/PacketBuffer.h"
#include "ECBase/ECString.h"
#include <new>

namespace ECMemory
{
}

extern "C" void *__cdecl memcpy(void *dst, const void *src, size_t count);

void *__cdecl memcpy(void *dst, const void *src, unsigned int count);

#include <stddef.h>
namespace
{
typedef DADM::PacketBuffer StdLayoutClass0;
typedef char StdOffset0_data[offsetof(StdLayoutClass0, data) == 0x0 ? 1 : -1];
typedef char StdOffset0_cursor[offsetof(StdLayoutClass0, cursor) == 0x4 ? 1 : -1];
typedef char StdOffset0_size[offsetof(StdLayoutClass0, size) == 0x8 ? 1 : -1];
typedef char StdOffset0_consumed[offsetof(StdLayoutClass0, consumed) == 0xC ? 1 : -1];
} // namespace

// From src/Online/0x004A49B0_DADM_PacketBuffer_PacketBuffer.cpp
// FUNCTION: 0x004A49B0
DADM::PacketBuffer::PacketBuffer() throw()
{
    data = 0;
    size = 0;
    consumed = 0;
    cursor = 0;
}

// From src/Online/0x004A49C0_DADM_PacketBuffer_Free.cpp
// FUNCTION: 0x004A49C0
void DADM::PacketBuffer::Free()
{
    if (data != 0)
    {
        ::operator delete(data);
    }
    data = 0;
}

// From src/Online/0x004A49E0_DADM_PacketBuffer_ReadDword.cpp
// FUNCTION: 0x004A49E0
unsigned int DADM::PacketBuffer::ReadDword()
{
    unsigned int v = *dwordCursor;
    consumed += 4;
    dwordCursor += 1;
    return v;
}

// From src/Online/0x004A49F0_DADM_PacketBuffer_ReadByte.cpp
// FUNCTION: 0x004A49F0
unsigned char DADM::PacketBuffer::ReadByte()
{
    unsigned char b = *this->cursor;
    this->count = this->count + 1;
    this->cursor = this->cursor + 1;
    return b;
}

// From src/Online/0x004A4A00_DADM_PacketBuffer_ReadWChars.cpp
// FUNCTION: 0x004A4A00
void DADM::PacketBuffer::ReadWChars(void *dest, unsigned int count)
{
    unsigned int bytes = count * 2;
    memcpy(dest, cursor, bytes);
    cursor += bytes;
    consumed += bytes;
}

// From src/Online/0x004A4A30_DADM_PacketBuffer_WriteDword.cpp
// FUNCTION: 0x004A4A30
void DADM::PacketBuffer::WriteDword(unsigned int value)
{
    *dwordCursor = value;
    dwordCursor += 1;
    consumed += 4;
}

// FUNCTION: 0x004A5590
DADM::PacketBuffer::~PacketBuffer() throw()
{
    Free();
}

// From src/Online/0x004A5750_DADM_PacketBuffer_WriteWString.cpp
// FUNCTION: 0x004A5750
void DADM::PacketBuffer::WriteWString(const ECBase::PoolString &str)
{
    unsigned int count = str.size();
    WriteDword(count * 2);
    WriteWChars((void *)str.c_str(), count);
}

// From src/Online/0x004A4A50_DADM_PacketBuffer_WriteByte.cpp
// FUNCTION: 0x004A4A50
void DADM::PacketBuffer::WriteByte(unsigned char value)
{
    *cursor = value;
    cursor += 1;
    consumed += 1;
}

// From src/Online/0x004A4A70_DADM_PacketBuffer_WriteBytes.cpp
// FUNCTION: 0x004A4A70
void DADM::PacketBuffer::WriteBytes(void *src, unsigned int length)
{
    memcpy(cursor, src, length);
    cursor += length;
    consumed += length;
}

// From src/Online/0x004A4AA0_DADM_PacketBuffer_WriteWChars.cpp
// FUNCTION: 0x004A4AA0
void DADM::PacketBuffer::WriteWChars(void *src, unsigned int count)
{
    unsigned int n = count * 2;
    memcpy(cursor, src, n);
    cursor += n;
    consumed += n;
}

// From src/Online/0x004A55A0_DADM_PacketBuffer_Allocate.cpp
// FUNCTION: 0x004A55A0
bool DADM::PacketBuffer::Allocate(unsigned int size)
{
    Free();
    void *dst = ::operator new(size);
    data = dst;
    this->size = size;
    cursor = static_cast<unsigned char *>(dst);
    consumed = 0;
    if (dst == 0)
    {
        return false;
    }
    memset(dst, 0, size);
    return true;
}

// From src/Online/0x004A55F0_DADM_PacketBuffer_Append.cpp
// FUNCTION: 0x004A55F0
DADM::PacketBuffer *DADM::PacketBuffer::Append(void *appendData, unsigned int length)
{
    PacketBuffer *r = new PacketBuffer();
    if (data != 0)
    {
        r->Allocate(size + length);
        memcpy(r->data, data, size);
        memcpy(static_cast<char *>(r->data) + size, appendData, length);
    }
    return r;
}

// From src/Online/0x004A5660_DADM_PacketBuffer_ReadWString.cpp
// FUNCTION: 0x004A5660
ECBase::PoolString *DADM::PacketBuffer::ReadWString(ECBase::PoolString *out)
{
    ECBase::PoolString *result = (ECBase::PoolString *volatile &)out;
    volatile unsigned int zero = 0;
    unsigned int bytes = ReadDword();
    unsigned int count = bytes >> 1;
    __assume(count <= 0x7fffffffu);
    wchar_t *buffer = new wchar_t[count + 1];
    ReadWChars(buffer, count);
    ((ECBase::ECString *)result)->ECBase::ECString::ECString(buffer, count);
    delete[] buffer;
    return out;
}
