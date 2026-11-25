// Candidate for 0x004168F0 Eclipse::PlatformWin32::PlatformWin32.

#include "Eclipse/IPlatform.h"  // verified class header (tools/adopt.py)
#include "WStringMap.h"  // verified class header (tools/adopt.py)
namespace Eclipse {

}



#include "Eclipse/PlatformWin32.h"


// FUNCTION: 0x004168F0
Eclipse::PlatformWin32::PlatformWin32(void* hInstance, void* arg2, int nCmdShow)
    : unk44(hInstance), unk4C(arg2), unk48(0), unk50(0xdeadbeef), unk54(0xdeadbeef), unk58(nCmdShow),
      unk5C(false), cursorClipped(false), cursorHeld(false), fullscreen(false), unk60(false), windowActive(true),
      cursors(0), currentCursor(0), lastMouseX(0), lastMouseY(0)
{
}
