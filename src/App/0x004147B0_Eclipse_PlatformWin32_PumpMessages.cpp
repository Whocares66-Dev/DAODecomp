#include "Multithreading/ThreadManager.h"
#include <windows.h>
#include "Eclipse/IPlatform.h"  // verified class header (tools/adopt.py)
#include "Input/DeviceStates.h"
#include "ECInput/RawInputWin32.h"

#include "Eclipse/PlatformWin32.h"


// FUNCTION: 0x004147B0
bool Eclipse::PlatformWin32::PumpMessages(int* exitCode)
{
    Input::DeviceStates* ds = (Input::DeviceStates*)Input::DeviceStates::Get();
    ECInput::RawInputWin32* raw = (ECInput::RawInputWin32*)ds->GetRawInputDevice();
    raw->ClearTypedInput();
    if (fullscreen) {
        ClipCursorToWindow();
    } else {
        UnclipCursor();
    }
    MSG msg;
    BOOL r = PeekMessageW(&msg, 0, 0, 0, 1);
    while (true) {
        if (r == 0) {
            return false;
        }
        if (msg.message == 0x12) {
            break;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
        r = PeekMessageW(&msg, 0, 0, 0, 1);
    }
    Multithreading::ThreadManager* tm = (Multithreading::ThreadManager*)Multithreading::ThreadManager::Get();
    tm->RequestShutdown();
    *exitCode = msg.wParam;
    return true;
}
