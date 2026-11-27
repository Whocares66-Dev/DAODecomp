// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GStd.h"

// Case-insensitive C string comparison wrapper forwarding to _stricmp.
// FUNCTION: 0x0091F890
int gfc_stricmp(const char* dest, const char* src)
{
    return _stricmp(dest, src);
}
