#include "DADM/PacketBuffer.h"

// FUNCTION: 0x004A5660
ECBase::PoolString* DADM::PacketBuffer::ReadWString(ECBase::PoolString* out)
{
    ECBase::PoolString* result = (ECBase::PoolString* volatile&)out;
    volatile unsigned int zero = 0;
    unsigned int bytes = ReadDword();
    unsigned int count = bytes >> 1;
    __assume(count <= 0x7fffffffu);
    wchar_t* buffer = new wchar_t[count + 1];
    ReadWChars(buffer, count);
    result->basic_string::basic_string(buffer, count);
    delete[] buffer;
    return out;
}
