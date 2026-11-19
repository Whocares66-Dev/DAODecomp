namespace Eclipse {
class PlatformWin32 {
public:
    static int __stdcall OnWindowMessage(PlatformWin32* self, void* hwnd, unsigned int msg, unsigned int wParam, long lParam);
    static int __stdcall WindowProc(void* hwnd, unsigned int msg, unsigned int wParam, long lParam);
};
}

extern Eclipse::PlatformWin32* g_platform;

// FUNCTION: 0x00415260
int __stdcall Eclipse::PlatformWin32::WindowProc(void* hwnd, unsigned int msg, unsigned int wParam, long lParam)
{
    return OnWindowMessage(g_platform, hwnd, msg, wParam, lParam);
}
