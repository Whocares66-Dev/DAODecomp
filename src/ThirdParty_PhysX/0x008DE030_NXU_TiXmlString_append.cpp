#include <string.h>

namespace NXU {
class TiXmlString {
public:
    void reserve(unsigned n);
    TiXmlString& append(const char* str, unsigned len);
    char* rep;
};
}

// FUNCTION: 0x008DE030
NXU::TiXmlString& NXU::TiXmlString::append(const char* str, unsigned len)
{
    unsigned newSize = *(unsigned*)rep + len;
    if (newSize > *((unsigned*)rep + 1))
        reserve(newSize + *((unsigned*)rep + 1));
    memmove(rep + *(unsigned*)rep + 8, str, len);
    *(unsigned*)rep = newSize;
    rep[newSize + 8] = 0;
    return *this;
}
