#include <windows.h>
#pragma optimize("s", on)
extern HMODULE DAT_00C3F9C8;
extern int DAT_00C4DAE4;
// Releases the loaded library and clears its associated state.
// FUNCTION: 0x00908EB5
int FUN_00908EB5()
{
    if (DAT_00C3F9C8)
    {
        FreeLibrary(DAT_00C3F9C8);
        DAT_00C3F9C8 = 0;
    }
    DAT_00C4DAE4 = 0;
    return 1;
}
