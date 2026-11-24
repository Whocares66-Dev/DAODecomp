#include "ECBase/ECString.h"
// FUNCTION: 0x007294F0
namespace GUI {
void* __stdcall IntToStaticString(int unused, int value)
{
    static ECBase::ECString s_buffer;
    ((ECBase::ECString*)&s_buffer)->IntToWide(value);
    return &s_buffer;
}
}
