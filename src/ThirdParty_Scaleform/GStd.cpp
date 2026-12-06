// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include <wchar.h>
#include "gfx/GStd.h"

// Case-insensitive C string comparison wrapper forwarding to _stricmp.
// FUNCTION: 0x0090B0D0 gfc_sprintf
size_t (*GStdFormatString())(char *, size_t, const char *, ...)
{
    return &gfc_sprintf;
}
