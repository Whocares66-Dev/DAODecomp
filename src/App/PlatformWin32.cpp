// The original translation unit of the object 0x00413870..0x00416D60 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AppPCH.h"
#include <limits>
#include "Eclipse/SplashScreen.h"
#include "Eclipse/PlatformWin32.h"
#include <string.h>
#include "CClientOptions.h"
#include "CpuFeatures.h"
#include "ECFileAccess/Aliases.h"
#include "ECInput/Event.h"
#include "ECInput/RawInputWin32.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/ISceneInstance.h"
#include "Input/DeviceStates.h"
#include "Multithreading/ThreadManager.h"
#include "Physics/PhysicsManager.h"
#include "Renderer/EclipseUmbraScene.h"
#include "dao_vc8_intrin.h"
#include "Console/Console.h"
#include "InputModes.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "CommitOptionsMessage.h"
#include "MessageRegistry.h"
#include "ECBase/ECString.h"
#include <xlocale>
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <sstream>
#include <vector>
#include <wchar.h>
#include <process.h>
#pragma intrinsic(wcslen)

namespace ECMemory
{
void __cdecl Free(void *p);

}

extern CClientOptions *g_ClientOptions;

extern Eclipse::IGraphicsInternal *g_graphics;

extern Eclipse::IPlatform *g_platform;

Eclipse::SplashScreen g_splashScreen;

namespace Eclipse
{
HWND g_splashOwner;

int *g_splashPixels;

int *g_splashDibBits;

HDC g_splashWindowDC;

HDC g_splashMemoryDC;

HBITMAP g_splashDibSection;

int g_splashWidth;

int g_splashHeight;

int g_splashWindowX;

int g_splashWindowY;

} // namespace Eclipse

static __forceinline Renderer::EclipseUmbraScene *GetUmbraScene(Graphics::ISceneInstance *scene)
{
    return scene->umbraScene;
}

Messages::ClassInfo CommitOptionsMessage::s_classInfo = {-1, 0};

unsigned int CommitOptionsMessage::GetType::s_guard;

// From src/App/0x00413870_Eclipse_SplashScreen_Destroy.cpp
// FUNCTION: 0x00413870
void Eclipse::SplashScreen::Destroy()
{
    if (this->hdc10 != 0)
    {
        ReleaseDC(this->hwnd, this->hdc10);
        this->hdc10 = 0;
    }
    if (this->hwnd != 0)
    {
        ShowWindow(this->hwnd, 0);
        DestroyWindow(this->hwnd);
        this->hwnd = 0;
    }
    if (this->obj4 != 0)
    {
        DeleteObject(this->obj4);
        this->obj4 = 0;
    }
    if (this->obj14 != 0)
    {
        DeleteObject(this->obj14);
        this->obj14 = 0;
    }
    if (this->obj18 != 0)
    {
        DeleteObject(this->obj18);
        this->obj18 = 0;
    }
    ECMemory::Free(this->mem8);
    this->mem8 = 0;
}

// FUNCTION: 0x004138F0
bool Eclipse::PlatformWin32::HideMainWindow()
{
    ShowWindow(mainWindow, 0);
    return true;
}

// FUNCTION: 0x00413900
void Eclipse::PlatformWin32::ClipCursorToWindow()
{
    RECT windowRect;
    RECT clientRect;
    RECT clipRect;
    GetWindowRect(mainWindow, &windowRect);
    ::GetClientRect(mainWindow, &clientRect);
    int wr = windowRect.right;
    int half = ((clientRect.left - (windowRect.left + clientRect.right)) + wr) / 2;
    clipRect.left = windowRect.left + half;
    clipRect.right = wr - half;
    clipRect.bottom = windowRect.bottom - half;
    clipRect.top = ((clientRect.top - clientRect.bottom) - half) + windowRect.bottom;
    if (cursorHeld)
    {
        this->clipRect = clipRect;
        cursorClipped = true;
        return;
    }
    ClipCursor(&clipRect);
    cursorClipped = true;
}

// FUNCTION: 0x004139A0
void Eclipse::PlatformWin32::UnclipCursor()
{
    if (cursorClipped)
    {
        if (!cursorHeld)
        {
            ClipCursor(NULL);
        }
        cursorClipped = false;
    }
}

// FUNCTION: 0x004139C0
bool Eclipse::PlatformWin32::GetCursorEdge(int *out)
{
    POINT pt;
    if (GetCursorPos(&pt) == 1)
    {
        if (ScreenToClient(mainWindow, &pt) != 0)
        {
            if (pt.x <= 0)
            {
                out[0] = -1;
            }
            else
            {
                int n = g_graphics->vf40() - 1;
                out[0] = (pt.x >= n);
            }
            if (pt.y <= 0)
            {
                out[1] = -1;
            }
            else
            {
                int n = g_graphics->GetFrequency() - 1;
                out[1] = (pt.y >= n);
            }
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00413A70
bool Eclipse::PlatformWin32::DestroyMainWindow()
{
    if (mainWindow != 0)
    {
        UnregisterHotKey(mainWindow, 0);
        DestroyWindow(mainWindow);
        mainWindow = 0;
    }
    return true;
}

// FUNCTION: 0x00413AA0
bool Eclipse::PlatformWin32::PumpSplashScreenMessages()
{
    MSG msg;
    while (PeekMessageW(&msg, g_splashScreen.hwnd, 0, 0, 1))
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return true;
}

// FUNCTION: 0x00413B00
void Eclipse::PlatformWin32::DestroySplashScreen()
{
    g_splashScreen.Destroy();
}

// FUNCTION: 0x00413B10
HWND Eclipse::PlatformWin32::MakeWindow(int width, int height)
{
    RECT desk;
    RECT win;
    HWND hWnd = GetDesktopWindow();
    ::GetClientRect(hWnd, &desk);
    SetRect(&win, 0, 0, width, height);
    AdjustWindowRectEx(&win, 0x80ca0000, 0, 0x40000);
    const long &top = win.top;
    const long &bottom = win.bottom;
    const long &right = win.right;
    const long &left = win.left;
    _ReadWriteBarrier();
    int y = (((top - bottom) - desk.top) + desk.bottom) / 2;
    int x = (((left - right) - desk.left) + desk.right) / 2;
    int w = right - left;
    int h = bottom - top;
    return CreateWindowExW(0x40000, L"DragonAge", L"DragonAge", 0x80ca0000, x, y, w, h, NULL, NULL, instanceHandle,
                           NULL);
}

// From src/App/0x00413BD0_Eclipse_SplashScreen_WindowProc.cpp
// FUNCTION: 0x00413BD0
int __stdcall Eclipse::SplashScreen::WindowProc(void *hwnd, unsigned int msg, unsigned int wParam, int lParam)
{
    if (msg != 0x14)
    {
        return DefWindowProcW((HWND)hwnd, msg, wParam, lParam);
    }
    HDC hdcSrc = GetDC(0);
    BitBlt(Eclipse::g_splashMemoryDC, 0, 0, Eclipse::g_splashWidth, Eclipse::g_splashHeight, hdcSrc,
           Eclipse::g_splashWindowX, Eclipse::g_splashWindowY, 0xcc0020);
    ReleaseDC(0, hdcSrc);
    int *pix = Eclipse::g_splashPixels;
    int *dib = Eclipse::g_splashDibBits;
    for (unsigned x = 0; x < (unsigned)Eclipse::g_splashWidth; ++x)
    {
        for (unsigned y = 0; y < (unsigned)Eclipse::g_splashHeight; ++y)
        {
            unsigned idx = Eclipse::g_splashWidth * y + x;
            dib[idx] = pix[idx];
        }
    }
    BitBlt(Eclipse::g_splashWindowDC, 0, 0, Eclipse::g_splashWidth, Eclipse::g_splashHeight, Eclipse::g_splashMemoryDC,
           0, 0, 0xcc0020);
    return 1;
}

// FUNCTION: 0x00413CB0
void Eclipse::PlatformWin32::ApplyPendingDisplayMode()
{
    if (!displayModePending)
    {
        return;
    }
    Renderer::EclipseUmbraScene *umbraScene = GetUmbraScene(g_graphics->GetCurrentScene());
    void(WINAPI * sleepFn)(DWORD) = Sleep;
    umbraScene->renderingSuspended = true;
    bool busy = true;
    while (busy)
    {
        busy = static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver())->IsInScene();
        if (busy)
        {
            sleepFn(10);
        }
    }
    if (HideMainWindow() == true)
    {
        if (!g_graphics->ChangeDisplayMode(mainWindow, displayHeight, displayWidth, fullscreen))
        {
            g_graphics->ChangeDisplayMode(mainWindow, -1, -1, false);
        }
    }
    displayModePending = false;
    GetUmbraScene(g_graphics->GetCurrentScene())->renderingSuspended = false;
    if (fullscreen)
    {
        ClipCursorToWindow();
        return;
    }
    UnclipCursor();
}

// FUNCTION: 0x00413D70
bool Eclipse::PlatformWin32::SetPendingDisplayMode(int a, int b, bool windowed)
{
    displayWidth = a;
    displayHeight = b;
    fullscreen = !windowed;
    displayModePending = true;
    return true;
}

// FUNCTION: 0x00413DA0
void Eclipse::PlatformWin32::SetForegroundWindow()
{
    ::SetForegroundWindow(mainWindow);
}

// FUNCTION: 0x00413DB0
void Eclipse::PlatformWin32::ShowMainWindow()
{
    ShowWindow(mainWindow, showCommand);
    UpdateWindow(mainWindow);
}

// FUNCTION: 0x00413DD0
void *Eclipse::PlatformWin32::GetClientRect(int *out)
{
    RECT rc;
    ::GetClientRect(mainWindow, &rc);
    out[0] = rc.left;
    int w = rc.right - rc.left;
    out[1] = rc.top;
    out[2] = w;
    out[3] = rc.bottom - rc.top;
    return out;
}

// FUNCTION: 0x00413E10
bool Eclipse::PlatformWin32::IsSSESupported()
{
    unsigned char *flag = (unsigned char *)CpuFeatures::Get();
    return *flag ? true : false;
}

// FUNCTION: 0x00413E20
bool Eclipse::PlatformWin32::InitializePhysics()
{
    return Physics::PhysicsManager::Get()->Initialize(1, 1);
}

// From src/Messaging/0x00413E50_CommitOptionsMessage_GetType.cpp
// FUNCTION: 0x00413E50
void *CommitOptionsMessage::GetType()
{
    if ((CommitOptionsMessage::GetType::s_guard & 1) == 0)
    {
        CommitOptionsMessage::GetType::s_guard = CommitOptionsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00413E90_CommitOptionsMessage_InitType.cpp
// FUNCTION: 0x00413E90
void CommitOptionsMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x00413EF0
void Eclipse::PlatformWin32::CreateSplashScreen()
{
    if (g_splashScreen.hwnd == 0)
    {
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
        wc.hInstance = instanceHandle;
        wc.hIcon = windowIcon;
        wc.hCursor = 0;
        wc.hbrBackground = 0;
        wc.lpszMenuName = 0;
        wc.lpszClassName = L"DASplash";
        ATOM atom = RegisterClassExW(&wc);
        if (atom != 0)
        {
            hbm = LoadBitmapW(instanceHandle, MAKEINTRESOURCEW(0x6e));
            if (hbm != 0)
            {
                GetObjectW(hbm, 0x18, &bm);
                int width = bm.bmWidth;
                int height = bm.bmHeight;
                SetRect(&rc1, 0, 0, width, height);
                AdjustWindowRect(&rc1, 0x88000000, 0);
                HWND desk = GetDesktopWindow();
                ::GetClientRect(desk, &rc2);
                int Y = ((rc2.bottom - rc2.top) - (rc1.bottom - rc1.top)) / 2;
                int X = ((rc2.right - rc2.left) - (rc1.right - rc1.left)) / 2;
                HWND hwnd = CreateWindowExW(0, L"DASplash", L"DragonAge", 0x88000000, X, Y, rc1.right - rc1.left,
                                            rc1.bottom - rc1.top, 0, 0, instanceHandle, 0);
                g_splashWindowX = X;
                g_splashWindowY = Y;
                g_splashScreen.hwnd = hwnd;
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
                g_splashDibSection = CreateDIBSection(hdc, &bmi, 0, (void **)&g_splashDibBits, 0, 0);
                g_splashWidth = width;
                g_splashHeight = height;
                SelectObject(g_splashMemoryDC, g_splashDibSection);
                g_splashOwner = (HWND)hbm;
                unsigned int size = height * width * 4;
                g_splashPixels = (int *)::operator new(size);
                memset(g_splashPixels, 0xff, size);
                unsigned int ok = GetDIBits(hdc, hbm, 0, height, g_splashPixels, &bmi, 0);
                if (ok > 0)
                {
                    ShowWindow(hwnd, 5);
                }
            }
        }
    }
}

// From src/Messaging/0x004141E0_CommitOptionsMessage_Clone.cpp
// FUNCTION: 0x004141E0
void *CommitOptionsMessage::Clone()
{
    return new CommitOptionsMessage(*this);
}

// From src/Messaging/0x00414250_CommitOptionsMessage_GetName.cpp
// FUNCTION: 0x00414250
void *CommitOptionsMessage::GetName()
{
    static ECBase::ECString s_name(L"CommitOptionsMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CommitOptionsMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CommitOptionsMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CommitOptionsMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CommitOptionsMessage::vf20(int, int, int, int)
{
}

// FUNCTION: 0x004142C0
ECBase::ECString Eclipse::PlatformWin32::GetExecutableVersion()
{
    unsigned valueLength;
    wchar_t *volatile versionText;
    wchar_t modulePath[MAX_PATH];
    DWORD infoSize;
    void *info;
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
    if (success == 0)
    {
        if (info != 0)
        {
            ::operator delete(info);
        }
    }
    else
    {
        translation = 0xffffffff;
        unsigned *translations;
        success = VerQueryValueW(info, L"\\VarFileInfo\\Translation", (LPVOID *)&translations, &valueLength);
        if (success != 0)
        {
            for (index = 0; index < valueLength / sizeof(*translations); ++index)
            {
                if (LOWORD(translations[index]) == MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US))
                {
                    translation = translations[index];
                    break;
                }
            }
            if (translation == 0xffffffff && valueLength)
            {
                translation = *translations;
            }
        }

        ECBase::ECString key;
        ECBase::ECString::Format(&key, L"\\StringFileInfo\\%04X%04X\\FileVersion", translation & 0xffff,
                                 translation >> 16);

        versionText = 0;
        success = VerQueryValueW(info, key.c_str(), (LPVOID *)&versionText, &valueLength);
        if (success != 0)
        {
            s_version.Assign(versionText);
        }
        if (info != 0)
        {
            ::operator delete(info);
        }
    }
    return s_version;
}

// From src/Input/0x004145A0_Input_DeviceStates_GetRawInputDevice.cpp
// FUNCTION: 0x004145A0 Input::DeviceStates::GetRawInputDevice
ECInput::IRawInput *Input::DeviceStates::GetRawInputDevice()
{
    unsigned index = GetRawInputDevice(0);
    return rawInputs[index];
}

// FUNCTION: 0x00414600
bool ECBase::ECString::operator<(const ECString &other)
{
    unsigned n = other._Mysize;
    const wchar_t *s = other.c_str();
    return compare(0, _Mysize, s, n) < 0;
}

// FUNCTION: 0x00414630
void Eclipse::PlatformWin32::HoldCursor()
{
    if (!cursorHeld)
    {
        RECT cr;
        RECT wr;
        GetWindowRect(mainWindow, &wr);
        ::GetClientRect(mainWindow, &cr);
        GetClipCursor(&clipRect);
        int half = ((wr.right - wr.left) - (cr.right - cr.left)) / 2;
        ECInput::RawInputWin32 *raw =
            (ECInput::RawInputWin32 *)((Input::DeviceStates *)Input::DeviceStates::Get())->GetRawInputDevice();
        RECT rc;
        int curX = const_cast<int &>(raw->cursorX);
        int curY = const_cast<int &>(raw->cursorY);
        rc.top = ((curY - cr.bottom) - half) + cr.top;
        rc.left = curX + wr.left + half;
        rc.top += wr.bottom;
        rc.bottom = rc.top + 1;
        rc.right = rc.left + 1;
        ClipCursor(&rc);
        int pt[2];
        int *point = pt;
        pt[0] = -1;
        pt[1] = -1;
        ((ECInput::RawInputWin32 *)((Input::DeviceStates *)Input::DeviceStates::Get())->GetRawInputDevice())
            ->SetHeldCursorPoint(point);
        ShowCursor(0);
        cursorHeld = true;
    }
}

// FUNCTION: 0x00414700
void Eclipse::PlatformWin32::ReleaseCursor()
{
    if (cursorHeld)
    {
        if (cursorClipped)
        {
            ClipCursor(&clipRect);
        }
        else
        {
            ClipCursor(0);
        }
        ((ECInput::RawInputWin32 *)((Input::DeviceStates *)Input::DeviceStates::Get())->GetRawInputDevice())
            ->SetHeldCursorPoint(&lastMouseX);
        ShowCursor(1);
        cursorHeld = false;
    }
}

// FUNCTION: 0x00414750
void Eclipse::PlatformWin32::SetCursorClientPosition(int x, int y)
{
    POINT pt;
    pt.x = x;
    pt.y = y;
    if (ClientToScreen(mainWindow, &pt))
    {
        SetCursorPos(pt.x, pt.y);
        ((ECInput::RawInputWin32 *)((Input::DeviceStates *)Input::DeviceStates::Get())->GetRawInputDevice())
            ->SetHeldCursorPoint(&x);
    }
}

// FUNCTION: 0x004147B0
bool Eclipse::PlatformWin32::PumpMessages(int *exitCode)
{
    Input::DeviceStates *ds = (Input::DeviceStates *)Input::DeviceStates::Get();
    ECInput::RawInputWin32 *raw = (ECInput::RawInputWin32 *)ds->GetRawInputDevice();
    raw->ClearTypedInput();
    if (fullscreen)
    {
        ClipCursorToWindow();
    }
    else
    {
        UnclipCursor();
    }
    MSG msg;
    BOOL r = PeekMessageW(&msg, 0, 0, 0, 1);
    while (true)
    {
        if (r == 0)
        {
            return false;
        }
        if (msg.message == 0x12)
        {
            break;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
        r = PeekMessageW(&msg, 0, 0, 0, 1);
    }
    Multithreading::ThreadManager *tm = (Multithreading::ThreadManager *)Multithreading::ThreadManager::Get();
    tm->RequestShutdown();
    *exitCode = msg.wParam;
    return true;
}

// FUNCTION: 0x00414860
void Eclipse::PlatformWin32::QueueKeyEvent(unsigned int vk, int lParam, bool isPress)
{
    BYTE keyState[256];
    WORD chars[2];

    unsigned char ch = 0;
    ECInput::RawInputWin32 *raw =
        (ECInput::RawInputWin32 *)((Input::DeviceStates *)Input::DeviceStates::Get())->GetRawInputDevice();
    unsigned int modifiers = raw->GetModifierMask();
    GetKeyboardState(keyState);
    int lp = *(volatile int *)&lParam;
    int n = ToAscii(vk, (lp >> 16) & 0xff, keyState, chars, 0);
    if (n > 0)
    {
        ch = (unsigned char)chars[0];
    }
    ECInput::WindowKeyEvent event;
    event.character = ch;
    event.keyCode = vk;
    event.state = isPress ? 0x20000 : 0x10000;
    event.modifiers = modifiers;
    ((ECInput::RawInputWin32 *)((Input::DeviceStates *)Input::DeviceStates::Get())->GetRawInputDevice())
        ->QueueEvent(event);
}

using ECInput::RawInputWin32;

typedef Input::DeviceStates DeviceStates;

extern const unsigned short DAT_00AF02C0;

struct InputLocals
{
    unsigned hotkeyCode, hotkeyMods, releaseStateCode, releaseCode, releaseMods;
    InputWord hotkeyState;
    unsigned hotkeyStateCode;
    InputWord releaseState;
    POINT heldPoint, clientPoint, leavePoint;
    InputWord hotkeyWord, releaseWord;
};

static __forceinline void SetNamedCursor(Eclipse::PlatformWin32 *window, const ECBase::ECString &name)
{
    window->SetCursorByName(const_cast<ECBase::ECString *>(&name));
}

static __forceinline void PushMode(const ECBase::ECString &name)
{
    InputModes::Get()->Push(&name);
}

// FUNCTION: 0x00414970
int __stdcall Eclipse::PlatformWin32::OnWindowMessage(PlatformWin32 *self, HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    InputLocals input;
    LRESULT result;
    switch (msg)
    {
    case WM_HOTKEY:
        if (wp != 0xfffffffe && wp != 0xffffffff && HIWORD(lp) == VK_SNAPSHOT)
        {
            input.hotkeyStateCode = 0x20000;
            input.hotkeyState.SetKeyboard(&input.hotkeyStateCode);
            input.hotkeyMods = 0;
            input.hotkeyCode = 0xb7;
            ECInput::Event event(input.hotkeyWord.MakeKeyboard(&input.hotkeyCode, &input.hotkeyMods),
                                 &input.hotkeyState.value, 0, 0);
            static_cast<RawInputWin32 *>(static_cast<DeviceStates *>(DeviceStates::Get())->GetRawInputDevice())
                ->SetPendingEvent(event);
        }
        result = DefWindowProcW(hwnd, msg, wp, lp);
        goto done;
    case WM_KEYDOWN: {
        Console::Console *c = static_cast<Console::Console *>(Console::Console::Get());
        switch (wp)
        {
        case VK_UP:
            c->NavigateHistory(true);
            break;
        case VK_DOWN:
            c->NavigateHistory(false);
            break;
        }
        self->QueueKeyEvent(wp, lp, true);
        result = DefWindowProcW(hwnd, msg, wp, lp);
        goto done;
    }
    case WM_KEYUP:
        if (wp == VK_SNAPSHOT)
        {
            input.releaseStateCode = 0x10000;
            input.releaseState.SetKeyboard(&input.releaseStateCode);
            input.releaseMods = 0;
            input.releaseCode = 0xb7;
            ECInput::Event event(input.releaseWord.MakeKeyboard(&input.releaseCode, &input.releaseMods),
                                 &input.releaseState.value, 0, 0);
            static_cast<RawInputWin32 *>(static_cast<DeviceStates *>(DeviceStates::Get())->GetRawInputDevice())
                ->SetPendingEvent(event);
        }
        else
            self->QueueKeyEvent(wp, lp, false);
        result = DefWindowProcW(hwnd, msg, wp, lp);
        goto done;
    case WM_SYSKEYUP:
        if (wp == VK_RETURN)
        {
            SmartData::Attribute<bool> &fullscreen = g_ClientOptions->fullScreen;
            fullscreen.Set(!fullscreen.Get());
            CommitOptionsMessage m;
            Messages::Send(&m, g_ClientOptions);
        }
        result = DefWindowProcW(hwnd, msg, wp, lp);
        goto done;
    case WM_CHAR: {
        bool enabled;
        enabled = true;
        if (!EclipseGame::Get() || (enabled = EclipseGame::Get()->IsConsoleEnabled()))
        {
            if ((unsigned short)wp == DAT_00AF02C0)
            {
                PushMode(L"Console");
                EclipseGame::Get()->consoleActive = true;
            }
            static_cast<Console::Console *>(Console::Console::Get())->OnCharacter(wp);
        }
        if (EclipseGame::Get()->consoleActive == 1 && enabled)
        {
            if ((short)wp == 10 || (short)wp == VK_RETURN)
            {
                static_cast<InputModes *>(InputModes::Get())->Pop(L"Console");
                EclipseGame::Get()->consoleActive = false;
            }
        }
        else if ((short)wp)
        {
            ECInput::TypedCharacter ch = {(wchar_t)wp};
            static_cast<RawInputWin32 *>(static_cast<DeviceStates *>(DeviceStates::Get())->GetRawInputDevice())
                ->AddTypedCharacter(ch);
        }
        result = DefWindowProcW(hwnd, msg, wp, lp);
        goto done;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        result = DefWindowProcW(hwnd, msg, wp, lp);
        goto done;
    case WM_ACTIVATE:
        if (!wp)
        {
            self->ReleaseCursor();
            self->UnclipCursor();
        }
        else
        {
            static_cast<RawInputWin32 *>(static_cast<DeviceStates *>(DeviceStates::Get())->GetRawInputDevice())
                ->skipKeyboardRead = true;
            if (g_ClientOptions && self->fullscreen)
                self->ClipCursorToWindow();
        }
        result = DefWindowProcW(hwnd, msg, wp, lp);
        goto done;
    case WM_NCHITTEST: {
        result = DefWindowProcW(hwnd, msg, wp, lp);
        if (result == HTCLIENT && !self->cursorInside)
        {
            SetCursor(static_cast<HCURSOR>(self->currentCursor));
            self->cursorInside = true;
            static_cast<RawInputWin32 *>(static_cast<DeviceStates *>(DeviceStates::Get())->GetRawInputDevice())
                ->cursorInside = true;
            SetNamedCursor(self, L"standard");
            TRACKMOUSEEVENT event;
            ZeroMemory(&event, sizeof(event));
            event.cbSize = sizeof(event);
            event.dwFlags = TME_LEAVE;
            event.hwndTrack = self->mainWindow;
            TrackMouseEvent(&event);
        }
        return result;
    }
    case WM_ACTIVATEAPP:
        if (wp)
        {
            RegisterHotKey(self->mainWindow, 0, 0, VK_SNAPSHOT);
            self->windowActive = true;
        }
        else
        {
            UnregisterHotKey(self->mainWindow, 0);
            self->windowActive = false;
        }
        break;
    case WM_CREATE:
    case WM_MOVE:
    case WM_SIZE:
    case WM_SETFOCUS:
        if (self->fullscreen)
            self->ClipCursorToWindow();
        break;
    case WM_KILLFOCUS:
        self->UnclipCursor();
        break;
    case WM_ERASEBKGND:
        if (EclipseGame::Get()->isInitialized)
            return 0;
        result = DefWindowProcW(hwnd, msg, wp, lp);
        goto done;
    case WM_MOUSEMOVE: {
        self->lastMouseX = (short)lp;
        self->lastMouseY = (short)HIWORD(lp);
        if (self->cursorHeld)
        {
            input.heldPoint.x = -1;
            input.heldPoint.y = -1;
            static_cast<RawInputWin32 *>(static_cast<DeviceStates *>(DeviceStates::Get())->GetRawInputDevice())
                ->SetHeldCursorPoint(&input.heldPoint);
        }
        else
        {
            input.clientPoint.x = (short)lp;
            input.clientPoint.y = (short)HIWORD(lp);
            static_cast<RawInputWin32 *>(static_cast<DeviceStates *>(DeviceStates::Get())->GetRawInputDevice())
                ->SetHeldCursorPoint(&input.clientPoint);
        }
        break;
    }
    case WM_LBUTTONDOWN:
        SetCapture(hwnd);
        break;
    case WM_LBUTTONUP:
        ReleaseCapture();
        break;
    case WM_MOUSEHOVER:
        break;
    case WM_MOUSELEAVE: {
        self->cursorInside = false;
        input.leavePoint.x = -1;
        input.leavePoint.y = -1;
        static_cast<RawInputWin32 *>(static_cast<DeviceStates *>(DeviceStates::Get())->GetRawInputDevice())
            ->SetHeldCursorPoint(&input.leavePoint);
        static_cast<RawInputWin32 *>(static_cast<DeviceStates *>(DeviceStates::Get())->GetRawInputDevice())
            ->cursorInside = false;
        break;
    }
    case WM_SYSCOMMAND:
        if (wp == SC_KEYMENU)
            break;
        result = DefWindowProcW(hwnd, msg, wp, lp);
        goto done;
    case WM_COPYDATA: {
        struct InstallerResult
        {
            int error;
            wchar_t name[1];
        };
        COPYDATASTRUCT *data = (COPYDATASTRUCT *)lp;
        if (data->dwData == 1)
        {
            ECBase::ECString name(static_cast<const InstallerResult *>(data->lpData)->name);
            int error = static_cast<const InstallerResult *>(data->lpData)->error;
            EclipseGame::Get()->GetOnlineFeatures()->HandleContentInstallerComplete(&name, error);
        }
        break;
    }
    default:
        result = DefWindowProcW(hwnd, msg, wp, lp);
        goto done;
    }
    result = 0;
done:
    return result;
}

// FUNCTION: 0x00415260
LRESULT CALLBACK Eclipse::PlatformWin32::WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    return OnWindowMessage(static_cast<Eclipse::PlatformWin32 *>(g_platform), hwnd, msg, wParam, lParam);
}

// FUNCTION: 0x00415490
void Eclipse::PlatformWin32::SetCursorByName(ECBase::ECString *name)
{
    if (cursorInside && !cursorHeld)
    {
        ECBase::ECString local_2c = name->ToLowerAscii();
        char hasCur;
        hasCur = local_2c.Right(4) != L".cur";
        if (hasCur)
        {
            local_2c.append(L".cur");
        }
        void **p = &cursors.GetOrDefault(local_2c);
        HCURSOR hCursor = (HCURSOR)*p;
        if (hCursor != 0 && hCursor != currentCursor)
        {
            SetCursor(hCursor);
            currentCursor = hCursor;
        }
    }
}

// FUNCTION: 0x00415740
void Eclipse::PlatformWin32::LoadCursorFile(const ECBase::ECString &name)
{
    ECBase::ECString file = ECFileAccess::Aliases::Get()->Path(ECBase::ECString(L"CURSORS:") + name.ToLowerAscii());
    void *cursor = LoadImageW(NULL, file.c_str(), 2, 0, 0, 0x10);
    if (!cursor)
        GetLastError();
    cursors.Insert(name.ToLowerAscii(), cursor);
}

// FUNCTION: 0x004158C0
void Eclipse::PlatformWin32::LoadCursors()
{
    LoadCursorFile("area_transition.cur");
    LoadCursorFile("area_transition_pressed.cur");
    LoadCursorFile("attack.cur");
    LoadCursorFile("attack_pressed.cur");
    LoadCursorFile("chest.cur");
    LoadCursorFile("chest_pressed.cur");
    LoadCursorFile("close.cur");
    LoadCursorFile("close_pressed.cur");
    LoadCursorFile("converse.cur");
    LoadCursorFile("converse_pressed.cur");
    LoadCursorFile("destroy.cur");
    LoadCursorFile("destroy_pressed.cur");
    LoadCursorFile("dialog.cur");
    LoadCursorFile("dialog_pressed.cur");
    LoadCursorFile("disabled_unlock.cur");
    LoadCursorFile("disabled_unlock_pressed.cur");
    LoadCursorFile("disarm.cur");
    LoadCursorFile("disarm_pressed.cur");
    LoadCursorFile("door.cur");
    LoadCursorFile("door_pressed.cur");
    LoadCursorFile("dragging.cur");
    LoadCursorFile("examine.cur");
    LoadCursorFile("examine_pressed.cur");
    LoadCursorFile("flip_cover.cur");
    LoadCursorFile("flip_cover_pressed.cur");
    LoadCursorFile("hand.cur");
    LoadCursorFile("hand2.cur");
    LoadCursorFile("ibeam.cur");
    LoadCursorFile("ibeam_pressed.cur");
    LoadCursorFile("invalid.cur");
    LoadCursorFile("invalid_pressed.cur");
    LoadCursorFile("invalid_move.cur");
    LoadCursorFile("open.cur");
    LoadCursorFile("open_inventory.cur");
    LoadCursorFile("open_inventory_pressed.cur");
    LoadCursorFile("open_pressed.cur");
    LoadCursorFile("panning.cur");
    LoadCursorFile("panning1.cur");
    LoadCursorFile("panning1_h.cur");
    LoadCursorFile("panning1_v.cur");
    LoadCursorFile("panning_h.cur");
    LoadCursorFile("panning_v.cur");
    LoadCursorFile("party_member.cur");
    LoadCursorFile("standard.cur");
    LoadCursorFile("standard_pressed.cur");
    LoadCursorFile("standard_targeting.cur");
    LoadCursorFile("standard_targeting_pressed.cur");
    LoadCursorFile("target_circle.cur");
    LoadCursorFile("target_circle_invalid.cur");
    LoadCursorFile("target_circle_pressed.cur");
    LoadCursorFile("target_cone.cur");
    LoadCursorFile("target_cone_invalid.cur");
    LoadCursorFile("target_cone_pressed.cur");
    LoadCursorFile("target_creature.cur");
    LoadCursorFile("target_creatureLock.cur");
    LoadCursorFile("target_creatureLock_pressed.cur");
    LoadCursorFile("target_creature_invalid.cur");
    LoadCursorFile("target_creature_pressed.cur");
    LoadCursorFile("target_inactive.cur");
    LoadCursorFile("target_pressed.cur");
    LoadCursorFile("topple.cur");
    LoadCursorFile("topple_pressed.cur");
    LoadCursorFile("trigger_trap.cur");
    LoadCursorFile("trigger_trap_pressed.cur");
    LoadCursorFile("unlock.cur");
    LoadCursorFile("unlock_pressed.cur");
    LoadCursorFile("use.cur");
    LoadCursorFile("use_pressed.cur");
    LoadCursorFile("hidden_cursor.cur");
}

// FUNCTION: 0x00416760
bool Eclipse::PlatformWin32::CreateMainWindow()
{
    if (!windowClassRegistered)
    {
        memset(&wc, 0, 0x30);
        wc.cbSize = 0x30;
        wc.style = 0xb;
        wc.lpfnWndProc = WindowProc;
        wc.cbClsExtra = 0;
        wc.cbWndExtra = 0;
        wc.hInstance = instanceHandle;
        wc.hIcon = windowIcon;
        wc.hCursor = 0;
        wc.hbrBackground = (HBRUSH)GetStockObject(4);
        wc.lpszMenuName = 0;
        wc.lpszClassName = L"DragonAge";
        if (!RegisterClassExW(&wc))
        {
            return false;
        }
        windowClassRegistered = true;
    }

    CClientOptions *options = g_ClientOptions;
    HWND hwnd = MakeWindow(options->resolutionWidth.Get(), options->resolutionHeight.Get());
    mainWindow = hwnd;
    displayWidth = options->resolutionWidth.Get();
    displayHeight = options->resolutionHeight.Get();
    fullscreen = options->fullScreen.Get();

    if (hwnd == 0)
    {
        return false;
    }
    ECBase::ECString s;
    s = "Dragon Age";
    SetWindowTextW(mainWindow, s.c_str());
    LoadCursors();
    return true;
}

// FUNCTION: 0x004168F0
Eclipse::PlatformWin32::PlatformWin32(void *hInstance, void *arg2, int nCmdShow)
    : instanceHandle(static_cast<HINSTANCE>(hInstance)), windowIcon(static_cast<HICON>(arg2)), mainWindow(0),
      displayWidth(0xdeadbeef), displayHeight(0xdeadbeef), showCommand(nCmdShow), windowClassRegistered(false),
      cursorClipped(false), cursorHeld(false), fullscreen(false), displayModePending(false), windowActive(true),
      cursors(0), currentCursor(0), lastMouseX(0), lastMouseY(0)
{
}

// FUNCTION: 0x004169A0
bool Eclipse::PlatformWin32::IsWindowActive()
{
    return windowActive;
}

// FUNCTION: 0x004169B0
Eclipse::PlatformWin32::~PlatformWin32()
{
    WStringMap<void *>::Iterator i;
    for (cursors.Begin(i); i.valid; cursors.Next(i))
    {
        DestroyCursor((HCURSOR)cursors.Value(i));
    }
}

// folded in the exe with Stub::GetDword_0x48 (0x0081F0F0)
void *Eclipse::PlatformWin32::vf10()
{
    return mainWindow;
}

// FUNCTION: 0x00416AD0
int __stdcall WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
    unsigned int restart;
    int result;
    result = -1;
    restart = 0;
    int hasUpdate = 0;
    ECBase::ECString updateArgs(L"");
    wchar_t exePath[MAX_PATH] = {0};
    wchar_t exeDir[MAX_PATH] = {0};
    GetModuleFileNameW(0, exePath, sizeof(exePath) - 1);
    wcsncpy(exeDir, exePath, wcsrchr(exePath, L'\\') - exePath);
    exeDir[wcslen(exeDir)] = 0;
    SetCurrentDirectoryW(exeDir);

    SECURITY_ATTRIBUTES security;
    memset(&security, 0, sizeof(security));
    security.nLength = sizeof(security);
    HANDLE mutex = CreateMutexW(&security, FALSE, L"dragonage");
    if (mutex != 0 && WaitForSingleObjectEx(mutex, 0, FALSE) == 0)
    {
        Eclipse::PlatformWin32 *platform =
            new Eclipse::PlatformWin32(hInstance, LoadIconW(hInstance, MAKEINTRESOURCEW(106)), nShowCmd);
        if (platform != 0)
        {
            if (Multithreading::ThreadManager::Create())
            {
                EclipseGame *game = static_cast<EclipseGame *>(EclipseGame::Create(platform));
                if (game != 0)
                {
                    result = game->Run(&ECBase::ECString(lpCmdLine));
                    hasUpdate = game->hasPendingUpdate;
                    restart = game->restartRequested;
                    if (hasUpdate != 0)
                        updateArgs = game->str1C4;
                    EclipseGame::Destroy();
                }
                Multithreading::ThreadManager::Destroy();
            }
            delete platform;
        }
        CloseHandle(mutex);
        if (restart != 0)
        {
            if (hasUpdate != 0)
            {
                _execl("DAUpdater.exe", "DAUpdater.exe", updateArgs.ToNarrow().c_str(), 0);
            }
            else
                _execl("DragonAge.exe", "DragonAge.exe", "-autoload", 0);
        }
        return result;
    }
    return -1;
}

#pragma bss_seg(push, ".bss$inf1")
static float DAT_00c1d3d8 = std::numeric_limits<float>::infinity();
#pragma bss_seg(pop)

#pragma bss_seg(push, ".bss$inf2")
static double DAT_00c1d3d0 = std::numeric_limits<double>::infinity();
#pragma bss_seg(pop)

// FUNCTION: 0x00ACE380 `dynamic initializer for 'DAT_00c1d3d8''
// FUNCTION: 0x00ACE390 `dynamic initializer for 'DAT_00c1d3d0''
