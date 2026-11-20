#include <string.h>
#pragma intrinsic(strlen)

namespace NXU {
class TiXmlString {
public:
    __declspec(noinline) void append(const char* s, unsigned n) { rep = (char*)s + n; }
    void operator=(const char* copy);
    char* rep;
};
}

using NXU::TiXmlString;

// FUNCTION: 0x004B5350
void TiXmlString::operator=(const char* copy)
{
    size_t len = strlen(copy);
    append(copy, len);
}
