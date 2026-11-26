// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GTypes.h"

extern const char* DAT_00C1A0D0;
extern const char* DAT_00C1A0D4;
extern const char* DAT_00C1A0D8;
extern const char* DAT_00C1A0DC;
extern const char* DAT_00C1A0E0;
extern const char* DAT_00C1A0E4;
extern const char* DAT_00C1A0E8;
extern const char* DAT_00C1A0EC;

// FUNCTION: 0x0099DE20 GetFontFlagsStr
static const char* GetFontFlagsStr(UInt flags)
{
    if (flags != 0)
    {
        if (flags & 0x10)
        {
            if ((flags & 3) == 3)
                return DAT_00C1A0EC;
            if (flags & 2)
                return DAT_00C1A0E4;
            if (flags & 1)
                return DAT_00C1A0E8;
            return DAT_00C1A0E0;
        }
        if ((flags & 3) == 3)
            return DAT_00C1A0DC;
        if (flags & 2)
            return DAT_00C1A0D4;
        if (flags & 1)
            return DAT_00C1A0D8;
    }
    return DAT_00C1A0D0;
}

const char* ForceEmit_GetFontFlagsStr(UInt flags)
{
    return GetFontFlagsStr(flags);
}
