#include "DADM/PacketBuffer.h"
#include "ECBase/ECString.h"
#include <new>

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
    ((ECBase::ECString*)result)->ECBase::ECString::ECString(buffer, count);
    delete[] buffer;
    return out;
}
