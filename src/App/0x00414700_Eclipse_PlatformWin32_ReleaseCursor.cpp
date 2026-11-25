// best attempt, score 8 (0 = match), Claude Haiku 5.5: 0 bytes differ (score 8 = only name warnings). Candidate is byte-exact. NAME: 0x00ADA4FC user32.dll!ClipCursor and 0x00ADA4AC user32.dll!ShowCursor cannot be declared as the library's names truthfully: the checker wants 'user32.dll!ClipCursor' (a dll-qualified name, not a valid C++ identifier); the Windows-SDK ClipCursor/ShowCursor declarations are the correct ones. Shapes that matched: if(cursorClipped){ClipCursor(&clipRect);}else{ClipCursor(0);} (a single ClipCursor with a ternary/phi gave xor eax instead of push 0); point pushed before Get: ((ECInput::RawInputWin32*)((Input::DeviceStates*)Input::DeviceStates::Get())->GetRawInputDevice())->SetHeldCursorPoint(&lastMouseX).
// Candidate for 0x00414700 Eclipse::PlatformWin32::ReleaseCursor. Check: python tools/daocheck.py <this file>

#include "Eclipse/PlatformWin32.h"
#include <windows.h>
#include "Eclipse/IPlatform.h"  // verified class header (tools/adopt.py)
// The reconstructed headers carry different vector declarations.
#include "ECInput/RawInputWin32.h"

// Keep DeviceStates bound to the verified raw-input interface while isolating
// the legacy interface declaration in its header.
#include "Input/DeviceStates.h"



// FUNCTION: 0x00414700
void Eclipse::PlatformWin32::ReleaseCursor()
{
    if (cursorHeld) {
        if (cursorClipped) {
            ClipCursor(&clipRect);
        } else {
            ClipCursor(0);
        }
        ((ECInput::RawInputWin32*)((Input::DeviceStates*)Input::DeviceStates::Get())->GetRawInputDevice())->SetHeldCursorPoint(&lastMouseX);
        ShowCursor(1);
        cursorHeld = false;
    }
}
