#include <windows.h>
#include <string.h>

void* __cdecl operator_new(unsigned int size);
extern HWND g_splashScreen;

namespace Eclipse {

extern HWND g_splashOwner;
extern void* g_splashPixels;
extern void* g_splashDibBits;
extern HDC g_splashWindowDC;
extern HDC g_splashMemoryDC;
extern HBITMAP g_splashDibSection;
extern int g_splashWidth;
extern int g_splashHeight;
extern int g_splashWindowX;
extern int g_splashWindowY;

class SplashScreen {
public:
    static int __stdcall WindowProc(void* hwnd, unsigned int msg, unsigned int wParam, long lParam);
};

class PlatformWin32 {
public:
    virtual ~PlatformWin32();
    virtual bool IsWindowActive();
    virtual void CreateMainWindow();
    virtual bool DestroyMainWindow();
    virtual void vf10();
    virtual void CreateSplashScreen();
    virtual bool PumpSplashScreenMessages();
    virtual void DestroySplashScreen();
    virtual int SetForegroundWindow();
    virtual int ShowMainWindow();
    virtual bool PumpMessages(int* exitCode);
    virtual void ClipCursorToWindow();
    virtual void UnclipCursor();
    virtual void HoldCursor();
    virtual void ReleaseCursor();
    virtual void SetCursorByName();
    virtual bool GetCursorEdge(int* out);
    virtual void SetCursorClientPosition(int x, int y);
    virtual void ApplyPendingDisplayMode();
    virtual void* GetClientRect(int* out);
    virtual void SetPendingDisplayMode(int a, int b, bool windowed);
    virtual bool IsSSESupported();
    virtual void InitializePhysics();
    virtual void* GetExecutableVersion(void* out);

    char pad0[0x40];
    void* unk44;
    int unk48;
    void* unk4C;
};

}

// FUNCTION: 0x00413EF0
void Eclipse::PlatformWin32::CreateSplashScreen()
{
    if (g_splashScreen == 0) {
        HBITMAP hbm;
        BITMAP bm;
        WNDCLASSEXW wc;
        RECT rc2;
        RECT rc1;
        memset(&wc, 0, 0x30);
        wc.cbSize = 0x30;
        wc.style = 3;
        wc.lpfnWndProc = (WNDPROC)SplashScreen::WindowProc;
        wc.cbClsExtra = 0;
        wc.cbWndExtra = 0;
        wc.hInstance = (HINSTANCE)unk44;
        wc.hIcon = (HICON)unk4C;
        wc.hCursor = 0;
        wc.hbrBackground = 0;
        wc.lpszMenuName = 0;
        wc.lpszClassName = L"DASplash";
        ATOM atom = RegisterClassExW(&wc);
        if (atom != 0) {
            hbm = LoadBitmapW((HINSTANCE)unk44, MAKEINTRESOURCEW(0x6e));
            if (hbm != 0) {
                GetObjectW(hbm, 0x18, &bm);
                int width = bm.bmWidth;
                int height = bm.bmHeight;
                SetRect(&rc1, 0, 0, width, height);
                AdjustWindowRect(&rc1, 0x88000000, 0);
                HWND desk = GetDesktopWindow();
                ::GetClientRect(desk, &rc2);
                int Y = ((rc2.bottom - rc2.top) - (rc1.bottom - rc1.top)) / 2;
                int X = ((rc2.right - rc2.left) - (rc1.right - rc1.left)) / 2;
                HWND hwnd = CreateWindowExW(0, L"DASplash", L"DragonAge", 0x88000000, X, Y,
                                            rc1.right - rc1.left, rc1.bottom - rc1.top,
                                            0, 0, (HINSTANCE)unk44, 0);
                g_splashWindowX = X;
                g_splashWindowY = Y;
                g_splashScreen = hwnd;
                BITMAPINFO bmi = {0};
                bmi.bmiHeader.biSize = 0x28;
                bmi.bmiHeader.biWidth = width;
                bmi.bmiHeader.biHeight = height;
                bmi.bmiHeader.biPlanes = 1;
                bmi.bmiHeader.biBitCount = 0x20;
                bmi.bmiHeader.biCompression = 0;
                HDC hdc = GetDC(hwnd);
                g_splashWindowDC = hdc;
                g_splashMemoryDC = CreateCompatibleDC(hdc);
                g_splashDibSection = CreateDIBSection(hdc, &bmi, 0, &g_splashDibBits, 0, 0);
                g_splashWidth = width;
                g_splashHeight = height;
                SelectObject(g_splashMemoryDC, g_splashDibSection);
                g_splashOwner = (HWND)hbm;
                unsigned int size = height * width * 4;
                g_splashPixels = operator_new(size);
                memset(g_splashPixels, 0xff, size);
                unsigned int ok = GetDIBits(hdc, hbm, 0, height, g_splashPixels, &bmi, 0);
                if (ok > 0) {
                    ShowWindow(hwnd, 5);
                }
            }
        }
    }
}
