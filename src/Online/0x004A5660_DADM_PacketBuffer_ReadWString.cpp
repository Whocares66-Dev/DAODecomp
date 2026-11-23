#include "DADM/PacketBuffer.h"

// FUNCTION: 0x004A5660
std::wstring* DADM::PacketBuffer::ReadWString(std::wstring* out)
{
    std::wstring* result = (std::wstring* volatile&)out;
    volatile unsigned int zero = 0;
    unsigned int bytes = ReadDword();
    unsigned int count = bytes >> 1;
    __assume(count <= 0x7fffffffu);
    wchar_t* buffer = new wchar_t[count + 1];
    ReadWChars(buffer, count);
    result->wstring::wstring(buffer, count);
    delete[] buffer;
    return out;
}
