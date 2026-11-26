#include "Eclipse/PlatformWin32.h"
#include <windows.h>
#include "Eclipse/IPlatform.h"
#include "Eclipse/IPlatform.h"  // verified class header (tools/adopt.py)
#include "CpuFeatures.h"
#include <string.h>
#include "Eclipse/SplashScreen.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "ECInput/RawInputWin32.h"
#include "Input/DeviceStates.h"
#include "Multithreading/ThreadManager.h"
#include "ECBase/ECString.h"
#include "WStringMap.h"
#include "WStringMap.h"  // verified class header (tools/adopt.py)
#include "ECFileAccess/Aliases.h"
#include "Physics/PhysicsManager.h"
#include <intrin.h>
#define _interlockedbittestandset dao_windows_bittestandset
#define _interlockedbittestandreset dao_windows_bittestandreset
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "Graphics.h"  // verified class header (tools/adopt.py)
#include "Eclipse/IGraphicsInternal.h"

extern HWND g_splashScreen;

namespace Eclipse {
extern HWND g_splashOwner;
}

namespace Eclipse {
extern void* g_splashPixels;
}

namespace Eclipse {
extern void* g_splashDibBits;
}

namespace Eclipse {
extern HDC g_splashWindowDC;
}

namespace Eclipse {
extern HDC g_splashMemoryDC;
}

namespace Eclipse {
extern HBITMAP g_splashDibSection;
}

namespace Eclipse {
extern int g_splashWidth;
}

namespace Eclipse {
extern int g_splashHeight;
}

namespace Eclipse {
extern int g_splashWindowX;
}

namespace Eclipse {
extern int g_splashWindowY;
}

namespace ECInput {
struct KeyEvent {
    unsigned int word; unsigned int state; unsigned int timestamp; unsigned int sequence;
};
}

extern Eclipse::IGraphicsInternal* g_graphics;

class Driver {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual bool vf50();
};

struct GfxInner {
    char pad0[0x4d];
    bool flag;
};

struct GfxSub {
    char pad0[0xd4];
    GfxInner* inner;
};


// From src/App/PlatformWin32.cpp
// FUNCTION: 0x004138F0
bool Eclipse::PlatformWin32::HideMainWindow()
{
    ShowWindow((HWND)unk48, 0);
    return true;
}

// From src/App/0x004139A0_Eclipse_PlatformWin32_UnclipCursor.cpp
// FUNCTION: 0x004139A0
void Eclipse::PlatformWin32::UnclipCursor()
{
    if (cursorClipped) {
        if (!cursorHeld) {
            ClipCursor(NULL);
        }
        cursorClipped = false;
    }
}

// From src/App/0x00413AA0_Eclipse_PlatformWin32_PumpSplashScreenMessages.cpp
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

// From src/App/0x00413D70_Eclipse_PlatformWin32_SetPendingDisplayMode.cpp
// FUNCTION: 0x00413D70
bool Eclipse::PlatformWin32::SetPendingDisplayMode(int a, int b, bool windowed)
{
    unk50 = a;
    unk54 = b;
    fullscreen = !windowed;
    unk60 = true;
    return true;
}

// From src/App/0x00413DA0_Eclipse_PlatformWin32_SetForegroundWindow.cpp
// FUNCTION: 0x00413DA0
int Eclipse::PlatformWin32::SetForegroundWindow()
{
    return ::SetForegroundWindow((HWND)unk48);
}

// From src/App/0x00413DD0_Eclipse_PlatformWin32_GetClientRect.cpp
// FUNCTION: 0x00413DD0
void* Eclipse::PlatformWin32::GetClientRect(int* out)
{
    RECT rc;
    ::GetClientRect((HWND)unk48, &rc);
    out[0] = rc.left;
    int w = rc.right - rc.left;
    out[1] = rc.top;
    out[2] = w;
    out[3] = rc.bottom - rc.top;
    return out;
}

// From src/App/0x00413E10_Eclipse_PlatformWin32_IsSSESupported.cpp
// FUNCTION: 0x00413E10
bool Eclipse::PlatformWin32::IsSSESupported()
{
    unsigned char* flag = (unsigned char*)CpuFeatures::Get();
    return *flag ? true : false;
}

// From src/App/0x00413E20_Eclipse_PlatformWin32_InitializePhysics.cpp
// FUNCTION: 0x00413E20
void Eclipse::PlatformWin32::InitializePhysics()
{
    Physics::PhysicsManager::Get()->Initialize(1, 1);
}

// From src/App/0x00413EF0_Eclipse_PlatformWin32_CreateSplashScreen.cpp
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
                g_splashPixels = ::operator new(size);
                memset(g_splashPixels, 0xff, size);
                unsigned int ok = GetDIBits(hdc, hbm, 0, height, g_splashPixels, &bmi, 0);
                if (ok > 0) {
                    ShowWindow(hwnd, 5);
                }
            }
        }
    }
}

// From src/App/0x004142C0_Eclipse_PlatformWin32_GetExecutableVersion.cpp
// FUNCTION: 0x004142C0
ECBase::ECString Eclipse::PlatformWin32::GetExecutableVersion()
{
    unsigned valueLength;
    wchar_t* volatile versionText;
    wchar_t modulePath[MAX_PATH];
    DWORD infoSize;
    void* info;
    BOOL success;
    unsigned index;
    unsigned translation;

    static ECBase::ECString s_version;
    if (!s_version.empty())
        return s_version;
    s_version.Assign(L"1.0");
    GetModuleFileNameW(NULL, modulePath, MAX_PATH);
    DWORD handle;
    infoSize = GetFileVersionInfoSizeW(modulePath, &handle);
    if (infoSize == 0)
        return s_version;
    info = new wchar_t[infoSize];
    success = GetFileVersionInfoW(modulePath, handle, infoSize, info);
    if (success == 0) {
        if (info != 0) {
            ::operator delete(info);
        }
    } else {
        translation = 0xffffffff;
        unsigned* translations;
        success = VerQueryValueW(info, L"\\VarFileInfo\\Translation", (LPVOID*)&translations, &valueLength);
        if (success != 0) {
            for (index = 0; index < valueLength / sizeof(*translations); ++index) {
                if (LOWORD(translations[index]) == MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US)) {
                    translation = translations[index];
                    break;
                }
            }
            if (translation == 0xffffffff && valueLength) {
                translation = *translations;
            }
        }

        ECBase::ECString key;
        ECBase::ECString::Format(&key,
                                 (unsigned short*)L"\\StringFileInfo\\%04X%04X\\FileVersion",
                                 translation & 0xffff, translation >> 16);

        versionText = 0;
        success = VerQueryValueW(info, key.c_str(), (LPVOID*)&versionText, &valueLength);
        if (success != 0) {
            s_version.Assign(versionText);
        }
        if (info != 0) {
            ::operator delete(info);
        }
    }
    return s_version;
}

// From src/App/0x00414700_Eclipse_PlatformWin32_ReleaseCursor.cpp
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

// From src/App/0x004147B0_Eclipse_PlatformWin32_PumpMessages.cpp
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

// From src/App/0x00414860_Eclipse_PlatformWin32_QueueKeyEvent.cpp
// FUNCTION: 0x00414860
void Eclipse::PlatformWin32::QueueKeyEvent(unsigned int vk, int lParam, bool isPress)
{
    BYTE keyState[256];
    ECInput::KeyEvent ev;
    WORD chars[2];

    unsigned char ch = 0;
    ECInput::RawInputWin32* raw = (ECInput::RawInputWin32*)((Input::DeviceStates*)Input::DeviceStates::Get())->GetRawInputDevice();
    unsigned int modifiers = raw->GetModifierMask();
    GetKeyboardState(keyState);
    int lp = *(volatile int*)&lParam;
    int n = ToAscii(vk, (lp >> 16) & 0xff, keyState, chars, 0);
    if (n > 0) {
        ch = (unsigned char)chars[0];
    }
    *(unsigned char*)&ev.sequence = ch;
    ev.word = vk;
    ev.state = isPress ? 0x20000 : 0x10000;
    ev.timestamp = modifiers;
    // The four words occupy the same argument block as a by-value KeyEvent.
    typedef void (ECInput::RawInputWin32::*QueueEventBlock)(ECInput::KeyEvent);
    (((ECInput::RawInputWin32*)((Input::DeviceStates*)Input::DeviceStates::Get())->GetRawInputDevice())
        ->*reinterpret_cast<QueueEventBlock>(&ECInput::RawInputWin32::QueueEvent))(ev);
}

// From src/App/0x00415490_Eclipse_PlatformWin32_SetCursorByName.cpp
// FUNCTION: 0x00415490
void Eclipse::PlatformWin32::SetCursorByName(ECBase::ECString* name)
{
    if (cursorInside && !cursorHeld) {
        ECBase::ECString local_2c = name->ToLowerAscii();
        char hasCur;
        hasCur = local_2c.Right(4) != L".cur";
        if (hasCur) {
            local_2c.append(L".cur");
        }
        void** p = &cursors.GetOrDefault(local_2c);
        HCURSOR hCursor = (HCURSOR)*p;
        if (hCursor != 0 && hCursor != currentCursor) {
            SetCursor(hCursor);
            currentCursor = hCursor;
        }
    }
}

// From src/App/0x00415740_Eclipse_PlatformWin32_LoadCursorFile.cpp
// FUNCTION: 0x00415740
void Eclipse::PlatformWin32::LoadCursorFile(ECBase::ECString* name) {
    ECBase::ECString file = ECFileAccess::Aliases::Get()->Path(ECBase::ECString(L"CURSORS:") + name->ToLowerAscii());
    void* cursor = LoadImageW(NULL, file.c_str(), 2, 0, 0, 0x10);
    if (!cursor) GetLastError();
    cursors.Insert(name->ToLowerAscii(), cursor);
}

// From src/App/0x004168F0_Eclipse_PlatformWin32_PlatformWin32.cpp
// FUNCTION: 0x004168F0
Eclipse::PlatformWin32::PlatformWin32(void* hInstance, void* arg2, int nCmdShow)
    : unk44(hInstance), unk4C(arg2), unk48(0), unk50(0xdeadbeef), unk54(0xdeadbeef), unk58(nCmdShow),
      unk5C(false), cursorClipped(false), cursorHeld(false), fullscreen(false), unk60(false), windowActive(true),
      cursors(0), currentCursor(0), lastMouseX(0), lastMouseY(0)
{
}

// From src/App/0x004169A0_Eclipse_PlatformWin32_IsWindowActive.cpp
// FUNCTION: 0x004169A0
bool Eclipse::PlatformWin32::IsWindowActive()
{
    return windowActive;
}

// From src/App/0x004169B0_Eclipse_PlatformWin32_PlatformWin32.cpp
// FUNCTION: 0x004169B0
Eclipse::PlatformWin32::~PlatformWin32()
{
    WStringMap<void*>::Iterator i;
    for (cursors.Begin(i); i.valid; cursors.Next(i)) {
        DestroyCursor((HCURSOR)cursors.Value(i));
    }
}

// From src/App/0x004139C0_Eclipse_PlatformWin32_GetCursorEdge.cpp
// FUNCTION: 0x004139C0
bool Eclipse::PlatformWin32::GetCursorEdge(int* out)
{
    POINT pt;
    if (GetCursorPos(&pt) == 1) {
        if (ScreenToClient((HWND)unk48, &pt) != 0) {
            if (pt.x <= 0) {
                out[0] = -1;
            } else {
                int n = g_graphics->vf40() - 1;
                out[0] = (pt.x >= n);
            }
            if (pt.y <= 0) {
                out[1] = -1;
            } else {
                int n = g_graphics->GetFrequency() - 1;
                out[1] = (pt.y >= n);
            }
            return true;
        }
    }
    return false;
}

// From src/App/0x00413CB0_Eclipse_PlatformWin32_ApplyPendingDisplayMode.cpp
// FUNCTION: 0x00413CB0
void Eclipse::PlatformWin32::ApplyPendingDisplayMode()
{
    if (!unk60) {
        return;
    }
    GfxSub* sub = (GfxSub*)g_graphics->GetCurrentScene();
    GfxInner* inner = sub->inner;
    void (WINAPI* sleepFn)(DWORD) = Sleep;
    inner->flag = true;
    bool busy = true;
    while (busy) {
        busy = static_cast<Driver*>(Graphics::GetCurrentDriver())->vf50();
        if (busy) {
            sleepFn(10);
        }
    }
    if (HideMainWindow() == true) {
        if (!g_graphics->ChangeDisplayMode((void*)unk48, unk54, unk50, fullscreen)) {
            g_graphics->ChangeDisplayMode((void*)unk48, -1, -1, false);
        }
    }
    unk60 = false;
    sub = (GfxSub*)g_graphics->GetCurrentScene();
    sub->inner->flag = false;
    if (fullscreen) {
        ClipCursorToWindow();
        return;
    }
    UnclipCursor();
}
