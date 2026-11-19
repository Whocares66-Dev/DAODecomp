#include <windows.h>

extern HWND g_splashScreen;

namespace Eclipse {
class PlatformWin32 {
public:
    bool PumpSplashScreenMessages();
};
}

// FUNCTION: 0x00413AA0
bool Eclipse::PlatformWin32::PumpSplashScreenMessages()
{
    MSG msg;
    while (PeekMessageW(&msg, g_splashScreen, 0, 0, 1)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return true;
}
