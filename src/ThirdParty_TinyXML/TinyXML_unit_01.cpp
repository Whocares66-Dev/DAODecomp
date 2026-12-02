#include <stdarg.h>
#include <stddef.h>

extern "C" int __cdecl _vsnprintf_s(char *dst, size_t size, size_t maxCount, const char *format, va_list args);

// Formatted write into a fixed buffer: vsnprintf_s with the buffer size as the
// maximum count.
// From src/ThirdParty_TinyXML/0x004B5940_FUN_004B5940.cpp
// FUNCTION: 0x004B5940
int FUN_004B5940(char *buf, size_t size, const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    int result = _vsnprintf_s(buf, size, size, fmt, args);
    va_end(args);
    return result;
}

#include "TiXml.h"

// Formats an int with "%d" into a 64-byte buffer, then sets the attribute from
// the text.

int FUN_004B5940(char *buf, unsigned int size, const char *fmt, ...);

// From src/ThirdParty_TinyXML/0x004B6E90_TiXmlElement_SetAttribute.cpp
// FUNCTION: 0x004B6E90
void TiXmlElement::SetAttribute(const char *name, int value)
{
    char buf[0x40];
    FUN_004B5940(buf, 0x40, "%d", value);
    SetAttribute(name, buf);
}

extern "C" int __cdecl isalpha(int);

// From src/ThirdParty_TinyXML/0x004B7120_FUN_004B7120.cpp
// FUNCTION: 0x004B7120
int __cdecl FUN_004B7120(unsigned char param_1, int param_2)
{
    if (param_1 < 0x7f)
        return isalpha(param_1);
    return 1;
}

extern "C" int __cdecl isalnum(int);
// From src/ThirdParty_TinyXML/0x004B7140_FUN_004B7140.cpp
// FUNCTION: 0x004B7140
int FUN_004B7140(unsigned char param_1, int param_2)
{
    if (param_1 < 0x7f)
        return isalnum(param_1);
    return 1;
}
