// best attempt, score 4 (0 = match), Claude Haiku 5.5: 0 bytes differ (score 4 = 1 reference problem). Code: return ::SetForegroundWindow((HWND)unk48) in PlatformWin32 with the proven class layout (pad0[0x40], unk44, unk48 at +0x48). Only remaining flag: NAME: 0x00ADA4C0 user32.dll!SetForegroundWindow is an import; the checker wants a namespace::class::member spelling, which cannot be declared truthfully for a Win32 import. Call is ::SetForegroundWindow from windows.h. Suspect the checker's reference-name check is the only issue.
// Candidate for 0x00413DA0 Eclipse::PlatformWin32::SetForegroundWindow. Check: python tools/daocheck.py <this file>

#include <windows.h>
#include "Eclipse/IPlatform.h"  // verified class header (tools/adopt.py)

#include "Eclipse/PlatformWin32.h"


// FUNCTION: 0x00413DA0
int Eclipse::PlatformWin32::SetForegroundWindow()
{
    return ::SetForegroundWindow((HWND)unk48);
}
