// Candidate for 0x00413D70 Eclipse::PlatformWin32::SetPendingDisplayMode.

#include "Eclipse/IPlatform.h"
#include "Eclipse/PlatformWin32.h"


// FUNCTION: 0x00413D70
bool Eclipse::PlatformWin32::SetPendingDisplayMode(int a, int b, bool windowed)
{
    unk50 = a;
    unk54 = b;
    fullscreen = !windowed;
    unk60 = true;
    return true;
}
