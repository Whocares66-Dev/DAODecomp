#include "GFxResource.h" // verified class header (tools/adopt.py)

extern int DAT_00C16DB0[];
extern int DAT_00C15F64[];
int __stdcall FUN_0090E7B0(const char **);

// From src/ThirdParty_Scaleform/0x0090C340_FUN_0090C340.cpp
// FUNCTION: 0x0090C340
bool FUN_0090C340(unsigned type, int *out)
{
    if (type < 0x55)
        *out = DAT_00C16DB0[type];
    else if (type - 1000 <= 5)
        *out = DAT_00C15F64[type];
    else
        *out = 0;
    return *out != 0;
}
