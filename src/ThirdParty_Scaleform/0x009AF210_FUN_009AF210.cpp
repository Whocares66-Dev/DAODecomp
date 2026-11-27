// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxIMEManager.h"

// Forwards IME status window acquisition to FUN_009AED90.
// FUNCTION: 0x009AF210
bool GFxIMEManager::FUN_009AF210()
{
    return FUN_009AED90();
}
