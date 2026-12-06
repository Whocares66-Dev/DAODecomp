// The original translation unit of the object 0x0087DD90..0x00880570 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include <new>
#include "MapWithDescriptor.h"
#include "LocString.h"
#include "ECInput/RawInputWin32.h"
#include "CClientOptions.h"
#include "Eclipse/PlatformWin32.h"
#include "EclipseGame.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<ECInput::TypedCharacter> &v, unsigned int n)
{
    v.resize(n);
}

} // namespace ECBase

extern CClientOptions *g_ClientOptions;

struct AxisTemps
{
    InputWord w;
    InputWord s;
};

__forceinline const unsigned int *AxisWord(AxisTemps &t, unsigned int axis)
{
    t.w.MakeAxis(&axis);
    return (const unsigned int *)t.s.CopyDword(&t.w.value);
}

#define BTN(n)                                                                                                         \
    if ((mouseButtons[n] & 0x80) && w->GetModifiers() == mask)                                                         \
        a->SetBool(true);                                                                                              \
    else                                                                                                               \
        a->SetBool(false);

__forceinline void AppendRelease(ECBase::ECDynArray<ECInput::Event> *out, const ECInput::Event &value)
{
    out->push_back(value);
}

using namespace ECInput;

__forceinline void AppendEvent(ECBase::ECDynArray<Event> *events, const Event &event)
{
    events->push_back(event);
}

struct DIDEVICEOBJECTDATA
{
    unsigned int dwOfs, dwData, dwTimeStamp, dwSequence, dwAppData;
};

struct Entry20
{
    int a[5];
};

extern "C" int __stdcall DirectInput8Create(void *hinst, unsigned int dwVersion, const void *riidltf, void **ppvOut,
                                            void *punkOuter);

// DirectInput's own data (dxguid.lib, dinput8.lib; the exe holds them at 0x00B47EA4, 0x00B47E44, 0x00B47E54,
// 0x00B47E2C, 0x00B47C24): the interface and device GUIDs and the keyboard and mouse data formats
struct _DIDATAFORMAT;

extern "C" const GUID IID_IDirectInput8W;

extern "C" const GUID GUID_SysKeyboard;

extern "C" const GUID GUID_SysMouse;

extern "C" const _DIDATAFORMAT c_dfDIKeyboard;

extern "C" const _DIDATAFORMAT c_dfDIMouse2;

__forceinline Eclipse::IPlatform *GameWindow(const EclipseGame *game)
{
    return game->platform;
}

#include "ECInput/Event.h"
#include "InputMapper.h"
#include "Messages/Message.h"

// FUNCTION: 0x0087DD90 ECInput::IRawInput::~IRawInput

// FUNCTION: 0x0087DDC0
void ECInput::RawInputWin32::RefreshDeviceStates()
{
    int hr = keyboard->GetDeviceState(0x100, keyboardState);
    bool ok = hr >= 0;
    keyboardOk = ok;
    if (!ok && (hr == (int)0x8007000c || hr == (int)0x8007001e))
    {
        keyboard->Acquire();
    }
    hr = mouse->GetDeviceState(0x14, mouseState);
    ok = hr >= 0;
    mouseOk = ok;
    if (!ok && (hr == (int)0x8007000c || hr == (int)0x8007001e))
    {
        mouse->Acquire();
    }
}

// FUNCTION: 0x0087DE40
ECBase::ECString *GraphicsStructures::ObjectNodeEmitterBlueprint::GetSemanticName()
{
    return &wsB;
}

// FUNCTION: 0x0087DE50
bool ECInput::RawInputWin32::IsScancodeDown(int *scancode)
{
    unsigned int v = (signed char)keyboardState[*scancode];
    return (v >> 7) & 1;
}

// FUNCTION: 0x0087DE70
void ECInput::RawInputWin32::QueryAxisState(unsigned int *word, Input::StateAnswer *answer)
{
    AxisTemps t;
    if (*word == *AxisWord(t, 0))
    {
        answer->SetInt(cursorX);
        return;
    }
    if (*word == *AxisWord(t, 1))
    {
        answer->SetInt(cursorY);
    }
}

// FUNCTION: 0x0087DF00
void ECInput::RawInputWin32::SetHeldCursorPoint(void *point)
{
    int *p = (int *)point;
    cursorX = p[0];
    cursorY = p[1];
}

// FUNCTION: 0x0087DF20
bool ECInput::RawInputWin32::Acquire()
{
    bool ok = true;
    if (keyboard != 0)
    {
        if (keyboard->Acquire() != 0)
        {
            ok = false;
        }
    }
    if (mouse != 0)
    {
        if (mouse->Acquire() != 0)
        {
            return false;
        }
    }
    return ok;
}

// FUNCTION: 0x0087DF60
int ECInput::RawInputWin32::IsModifierScancode(int *scancode)
{
    int sc = *scancode;
    if (sc == 0x36 || sc == 0x2a || sc == 0xb8 || sc == 0x38 || sc == 0x9d || sc == 0x1d)
        return 1;
    return 0;
}

// FUNCTION: 0x0087DFA0
unsigned int ECInput::RawInputWin32::GetModifierMask()
{
    int sc = 0x36;
    unsigned int edi;
    unsigned int esi;
    unsigned int r;
    if (IsScancodeDown(&sc) || (sc = 0x2a, IsScancodeDown(&sc)))
    {
        edi = 0x100000;
    }
    else
    {
        edi = 0;
    }
    sc = 0xb8;
    if (IsScancodeDown(&sc) || (sc = 0x38, IsScancodeDown(&sc)))
    {
        esi = 0x400000;
    }
    else
    {
        esi = 0;
    }
    sc = 0x9d;
    if (IsScancodeDown(&sc) || (sc = 0x1d, IsScancodeDown(&sc)))
    {
        r = 0x200000;
    }
    else
    {
        r = 0;
    }
    return r | esi | edi;
}

// FUNCTION: 0x0087E050
bool ECInput::RawInputWin32::IsKeyDown(unsigned int *word)
{
    InputWord w;
    w.value = *word;
    w.value = w.GetCode();
    return IsScancodeDown((int *)&w);
}

// FUNCTION: 0x0087E080
void ECInput::RawInputWin32::IsKeyDownWithModifiers(unsigned int *word, Input::StateAnswer *answer)
{
    unsigned int mask = GetModifierMask();
    {
        InputWord key = *(InputWord *)word;
        if (key.GetCode() != 0)
        {
            if (!IsKeyDown(word))
                return;
        }
    }
    bool down = ((InputWord *)word)->GetModifiers() == mask;
    answer->SetBool(down);
}

// FUNCTION: 0x0087E0E0
void ECInput::RawInputWin32::QueryMouseState(unsigned int *word, void *out)
{
    if (!mouseOk)
        return;
    InputWord *w = (InputWord *)word;
    Input::StateAnswer *a = (Input::StateAnswer *)out;
    unsigned int mask = GetModifierMask();
    if (w->GetCode() == 0x14)
    {
        a->SetInt(mouseX);
    }
    else if (w->GetCode() == 0x15)
    {
        a->SetInt(mouseY);
    }
    unsigned int c1 = w->GetCode();
    if (c1 == (g_ClientOptions->swapMouseButtons.Get() != 0) + 0xc)
    {
        BTN(0)
    }
    unsigned int c2 = w->GetCode();
    if (c2 == (g_ClientOptions->swapMouseButtons.Get() ? 0xc : 0xd))
    {
        BTN(1)
    }
    if (w->GetCode() == 0xe)
    {
        BTN(2)
    }
    if (w->GetCode() == 0xf)
    {
        BTN(3)
    }
    if (w->GetCode() == 0x10)
    {
        BTN(4)
    }
    if (w->GetCode() == 0x11)
    {
        BTN(5)
    }
    if (w->GetCode() == 0x12)
    {
        BTN(6)
    }
    if (w->GetCode() == 0x13)
    {
        BTN(7)
    }
}

// FUNCTION: 0x0087E350
void ECInput::RawInputWin32::GetInputState(unsigned int *word, void *out)
{
    switch (*word & 0xf0000000)
    {
    case 0x10000000:
        IsKeyDownWithModifiers(word, (Input::StateAnswer *)out);
        return;
    case 0x20000000:
        QueryMouseState(word, out);
        return;
    case 0x30000000:
        QueryAxisState(word, (Input::StateAnswer *)out);
        return;
    }
}

// FUNCTION: 0x0087E9F0
template <>
inline __declspec(noinline) void ECBase::ECDynArray<ECInput::TypedCharacter>::ReserveIfAboveSize(unsigned int n)
{
    if (n > this->InlineSize())
    {
        this->reserve(n);
    }
}

// FUNCTION: 0x0087EA20
template <> __declspec(noinline) void ECBase::ECDynArray<ECInput::WindowKeyEvent>::ReserveIfAboveSize(unsigned int n)
{
    if (n > this->InlineSize())
    {
        this->reserve(n);
    }
}

// FUNCTION: 0x0087EBD0 std::vector<ECInput::Event>::push_back
template __declspec(noinline) void std::vector<ECInput::Event>::push_back(const ECInput::Event &);

template __declspec(noinline) void std::vector<ECInput::WindowKeyEvent>::push_back(const ECInput::WindowKeyEvent &);

// FUNCTION: 0x0087EC60
void ECInput::RawInputWin32::AddTypedCharacter(TypedCharacter character)
{
    typedCharacters.push_back(character);
}

// FUNCTION: 0x0087EC80
void ECInput::RawInputWin32::QueueEvent(WindowKeyEvent event)
{
    windowKeyEvents.push_back(event);
}

// FUNCTION: 0x0087EE60
void ECInput::RawInputWin32::ClearTypedInput()
{
    typedCharacters.Clear(false);
    windowKeyEvents.Clear(false);
}

// FUNCTION: 0x0087EE80
void ECInput::RawInputWin32::ReleaseHeldKeys(void *sink)
{
    unsigned int mask = GetModifierMask();
    unsigned int cur = 0;
    unsigned int code = cur;
    void *vec = sink;
    do
    {
        if (!(unsigned char)IsModifierScancode((int *)&code))
        {
            if (IsScancodeDown((int *)&code))
            {
                InputWord a;
                InputWord b;
                sink = (void *)0x10000;
                code = cur;
                ((ECBase::ECDynArray<Event> *)vec)
                    ->push_back(Event(b.MakeKeyboard(&code, &mask), a.SetKeyboard((const unsigned int *)&sink), 0, 0));
                keyboardState[cur] = 0;
            }
        }
        ++cur;
        code = cur;
    } while (cur < 0x100);
}

// FUNCTION: 0x0087EF30
void ECInput::RawInputWin32::ReleaseHeldMouseButtons(ECBase::ECDynArray<ECInput::Event> *events)
{
    unsigned int mods = GetModifierMask();
    ECBase::ECDynArray<ECInput::Event> *vec = events;
    if (mouseButtons[0] & 0x80)
    {
        events = (ECBase::ECDynArray<ECInput::Event> *)0x10000;
        char c = g_ClientOptions->swapMouseButtons.Get();
        unsigned int code = (c != 0) + 0xc;
        vec->push_back(ECInput::Event(InputWord().MakeMouse(&code, &mods),
                                      InputWord().SetMouse((const unsigned int *)&events), 0, 0));
        mouseButtons[0] = 0;
    }
    if (mouseButtons[1] & 0x80)
    {
        events = (ECBase::ECDynArray<ECInput::Event> *)0x10000;
        char c = g_ClientOptions->swapMouseButtons.Get();
        unsigned int code = (c == 0) + 0xc;
        vec->push_back(ECInput::Event(InputWord().MakeMouse(&code, &mods),
                                      InputWord().SetMouse((const unsigned int *)&events), 0, 0));
        mouseButtons[1] = 0;
    }
    if (mouseButtons[2] & 0x80)
    {
        events = (ECBase::ECDynArray<ECInput::Event> *)0x10000;
        unsigned int code = 0xe;
        vec->push_back(ECInput::Event(InputWord().MakeMouse(&code, &mods),
                                      InputWord().SetMouse((const unsigned int *)&events), 0, 0));
        mouseButtons[2] = 0;
    }
    if (mouseButtons[3] & 0x80)
    {
        events = (ECBase::ECDynArray<ECInput::Event> *)0x10000;
        unsigned int code = 0xf;
        vec->push_back(ECInput::Event(InputWord().MakeMouse(&code, &mods),
                                      InputWord().SetMouse((const unsigned int *)&events), 0, 0));
        mouseButtons[3] = 0;
    }
    if (mouseButtons[4] & 0x80)
    {
        events = (ECBase::ECDynArray<ECInput::Event> *)0x10000;
        unsigned int code = 0x10;
        vec->push_back(ECInput::Event(InputWord().MakeMouse(&code, &mods),
                                      InputWord().SetMouse((const unsigned int *)&events), 0, 0));
        mouseButtons[4] = 0;
    }
    if (mouseButtons[5] & 0x80)
    {
        events = (ECBase::ECDynArray<ECInput::Event> *)0x10000;
        unsigned int code = 0x11;
        vec->push_back(ECInput::Event(InputWord().MakeMouse(&code, &mods),
                                      InputWord().SetMouse((const unsigned int *)&events), 0, 0));
        mouseButtons[5] = 0;
    }
    if (mouseButtons[6] & 0x80)
    {
        events = (ECBase::ECDynArray<ECInput::Event> *)0x10000;
        unsigned int code = 0x12;
        vec->push_back(ECInput::Event(InputWord().MakeMouse(&code, &mods),
                                      InputWord().SetMouse((const unsigned int *)&events), 0, 0));
        mouseButtons[6] = 0;
    }
    if (mouseButtons[7] & 0x80)
    {
        events = (ECBase::ECDynArray<ECInput::Event> *)0x10000;
        unsigned int code = 0x13;
        vec->push_back(ECInput::Event(InputWord().MakeMouse(&code, &mods),
                                      InputWord().SetMouse((const unsigned int *)&events), 0, 0));
        mouseButtons[7] = 0;
    }
}

// FUNCTION: 0x0087F210
void ECInput::RawInputWin32::EmitKeyReleases(unsigned int mask, void *sink)
{
    ECBase::ECDynArray<Event> *this_00 = (ECBase::ECDynArray<Event> *)sink;
    unsigned int i = 0;
    unsigned int local_1c = i;
    do
    {
        if (!(unsigned char)IsModifierScancode((int *)&local_1c))
        {
            if (IsScancodeDown((int *)&local_1c))
            {
                sink = (void *)0x10000;
                local_1c = i;
                InputWord wordA;
                InputWord wordB;
                AppendEvent(this_00, ECInput::Event(wordB.MakeKeyboard(&local_1c, (unsigned int *)&mask),
                                                    wordA.SetKeyboard((const unsigned int *)&sink), 0, 0));
            }
        }
        i += 1;
        local_1c = i;
    } while (i < 0x100);
}

// FUNCTION: 0x0087F2A0
void ECInput::RawInputWin32::EmitKeyPresses(unsigned int mask, void *sink)
{
    ECBase::ECDynArray<Event> *this_00 = (ECBase::ECDynArray<Event> *)sink;
    unsigned int i = 0;
    unsigned int local_1c = i;
    do
    {
        if (!(unsigned char)IsModifierScancode((int *)&local_1c))
        {
            if (IsScancodeDown((int *)&local_1c))
            {
                sink = (void *)0x20000;
                local_1c = i;
                InputWord wordA;
                InputWord wordB;
                AppendEvent(this_00, ECInput::Event(wordB.MakeKeyboard(&local_1c, (unsigned int *)&mask),
                                                    wordA.SetKeyboard((const unsigned int *)&sink), 0, 0));
            }
        }
        i += 1;
        local_1c = i;
    } while (i < 0x100);
}

// FUNCTION: 0x0087F330
void ECInput::RawInputWin32::EmitMouseButtonReleases(unsigned int param_1, ECBase::ECDynArray<Event> *param_2)
{
    ECBase::ECDynArray<Event> *out = param_2;
    if (mouseButtons[0] & 0x80)
    {
        param_2 = (ECBase::ECDynArray<Event> *)0x10000;
        unsigned int local_1c = (g_ClientOptions->swapMouseButtons.Get() != 0) + 0xc;
        InputWord a, b;
        AppendRelease(out, Event(b.MakeMouse(&local_1c, &param_1), a.SetMouse((unsigned int *)&param_2), 0, 0));
    }
    if (mouseButtons[1] & 0x80)
    {
        param_2 = (ECBase::ECDynArray<Event> *)0x10000;
        unsigned int local_1c = 0xc + (g_ClientOptions->swapMouseButtons.Get() == 0);
        InputWord a, b;
        AppendRelease(out, Event(a.MakeMouse(&local_1c, &param_1), b.SetMouse((unsigned int *)&param_2), 0, 0));
    }
    if (mouseButtons[2] & 0x80)
    {
        param_2 = (ECBase::ECDynArray<Event> *)0x10000;
        unsigned int local_1c = 0xe;
        InputWord a, b;
        AppendRelease(out, Event(a.MakeMouse(&local_1c, &param_1), b.SetMouse((unsigned int *)&param_2), 0, 0));
    }
    if (mouseButtons[3] & 0x80)
    {
        param_2 = (ECBase::ECDynArray<Event> *)0x10000;
        unsigned int local_1c = 0xf;
        InputWord a, b;
        AppendRelease(out, Event(a.MakeMouse(&local_1c, &param_1), b.SetMouse((unsigned int *)&param_2), 0, 0));
    }
    if (mouseButtons[4] & 0x80)
    {
        param_2 = (ECBase::ECDynArray<Event> *)0x10000;
        unsigned int local_1c = 0x10;
        InputWord a, b;
        AppendRelease(out, Event(a.MakeMouse(&local_1c, &param_1), b.SetMouse((unsigned int *)&param_2), 0, 0));
    }
    if (mouseButtons[5] & 0x80)
    {
        param_2 = (ECBase::ECDynArray<Event> *)0x10000;
        unsigned int local_1c = 0x11;
        InputWord a, b;
        AppendRelease(out, Event(a.MakeMouse(&local_1c, &param_1), b.SetMouse((unsigned int *)&param_2), 0, 0));
    }
    if (mouseButtons[6] & 0x80)
    {
        param_2 = (ECBase::ECDynArray<Event> *)0x10000;
        unsigned int local_1c = 0x12;
        InputWord a, b;
        AppendRelease(out, Event(a.MakeMouse(&local_1c, &param_1), b.SetMouse((unsigned int *)&param_2), 0, 0));
    }
    if (mouseButtons[7] & 0x80)
    {
        param_2 = (ECBase::ECDynArray<Event> *)0x10000;
        unsigned int local_1c = 0x13;
        InputWord a, b;
        AppendRelease(out, Event(a.MakeMouse(&local_1c, &param_1), b.SetMouse((unsigned int *)&param_2), 0, 0));
    }
}

// FUNCTION: 0x0087F5E0
void ECInput::RawInputWin32::EmitMouseButtonPresses(unsigned int param_1, ECBase::ECDynArray<Event> *param_2)
{
    ECBase::ECDynArray<Event> *out = param_2;
    if (mouseButtons[0] & 0x80)
    {
        param_2 = (ECBase::ECDynArray<Event> *)0x20000;
        unsigned int local_1c = (g_ClientOptions->swapMouseButtons.Get() != 0) + 0xc;
        InputWord a, b;
        AppendRelease(out, Event(b.MakeMouse(&local_1c, &param_1), a.SetMouse((unsigned int *)&param_2), 0, 0));
    }
    if (mouseButtons[1] & 0x80)
    {
        param_2 = (ECBase::ECDynArray<Event> *)0x20000;
        unsigned int local_1c = 0xc + (g_ClientOptions->swapMouseButtons.Get() == 0);
        InputWord a, b;
        AppendRelease(out, Event(a.MakeMouse(&local_1c, &param_1), b.SetMouse((unsigned int *)&param_2), 0, 0));
    }
    if (mouseButtons[2] & 0x80)
    {
        param_2 = (ECBase::ECDynArray<Event> *)0x20000;
        unsigned int local_1c = 0xe;
        InputWord a, b;
        AppendRelease(out, Event(a.MakeMouse(&local_1c, &param_1), b.SetMouse((unsigned int *)&param_2), 0, 0));
    }
    if (mouseButtons[3] & 0x80)
    {
        param_2 = (ECBase::ECDynArray<Event> *)0x20000;
        unsigned int local_1c = 0xf;
        InputWord a, b;
        AppendRelease(out, Event(a.MakeMouse(&local_1c, &param_1), b.SetMouse((unsigned int *)&param_2), 0, 0));
    }
    if (mouseButtons[4] & 0x80)
    {
        param_2 = (ECBase::ECDynArray<Event> *)0x20000;
        unsigned int local_1c = 0x10;
        InputWord a, b;
        AppendRelease(out, Event(a.MakeMouse(&local_1c, &param_1), b.SetMouse((unsigned int *)&param_2), 0, 0));
    }
    if (mouseButtons[5] & 0x80)
    {
        param_2 = (ECBase::ECDynArray<Event> *)0x20000;
        unsigned int local_1c = 0x11;
        InputWord a, b;
        AppendRelease(out, Event(a.MakeMouse(&local_1c, &param_1), b.SetMouse((unsigned int *)&param_2), 0, 0));
    }
    if (mouseButtons[6] & 0x80)
    {
        param_2 = (ECBase::ECDynArray<Event> *)0x20000;
        unsigned int local_1c = 0x12;
        InputWord a, b;
        AppendRelease(out, Event(a.MakeMouse(&local_1c, &param_1), b.SetMouse((unsigned int *)&param_2), 0, 0));
    }
    if (mouseButtons[7] & 0x80)
    {
        param_2 = (ECBase::ECDynArray<Event> *)0x20000;
        unsigned int local_1c = 0x13;
        InputWord a, b;
        AppendRelease(out, Event(a.MakeMouse(&local_1c, &param_1), b.SetMouse((unsigned int *)&param_2), 0, 0));
    }
}

// FUNCTION: 0x0087F890
ECInput::RawInputWin32::RawInputWin32()
    : cursorX(0), cursorY(0), previousCursorX(0), previousCursorY(0), mouseX(0), mouseY(0), skipKeyboardRead(false),
      pendingEvent(), keyboardOk(false), typedCharacters(0), windowKeyEvents(0), lastPressTime(),
      previousMouseModifiers(0), cursorInside(true), mouseOk(false)
{
    typedCharacters.ReserveIfAboveSize(0x14);
    windowKeyEvents.ReserveIfAboveSize(0x14);
    pendingEventSet = false;
    directInputInitialized = true;
    keyboard = 0;
    mouse = 0;
    directInput = 0;

    void *hInst = ((Eclipse::PlatformWin32 *)EclipseGame::Get()->platform)->instanceHandle;
    if (DirectInput8Create(hInst, 0x800, &IID_IDirectInput8W, (void **)&directInput, 0) < 0)
    {
        directInputInitialized = false;
    }

    struct
    {
        unsigned int dwSize;
        unsigned int dwHeaderSize;
        unsigned int dwObj;
        unsigned int dwHow;
        unsigned int dwData;
    } dipdw;
    dipdw.dwSize = 0x14;
    dipdw.dwHeaderSize = 0x10;
    dipdw.dwObj = 0;
    dipdw.dwHow = 0;
    dipdw.dwData = 0x400;

    if (directInputInitialized && directInput->CreateDevice(&GUID_SysKeyboard, &keyboard, 0) < 0)
    {
        directInputInitialized = false;
    }
    if (directInputInitialized && keyboard->SetDataFormat(&c_dfDIKeyboard) < 0)
    {
        directInputInitialized = false;
    }
    if (directInputInitialized)
    {
        void *hwnd = GameWindow(EclipseGame::Get())->vf10();
        if (keyboard->SetCooperativeLevel(hwnd, 6) < 0)
        {
            directInputInitialized = false;
        }
    }
    if (directInputInitialized && keyboard->SetProperty((void *)1, &dipdw) < 0)
    {
        directInputInitialized = false;
    }
    if (directInputInitialized && directInput->CreateDevice(&GUID_SysMouse, &mouse, 0) < 0)
    {
        directInputInitialized = false;
    }
    if (directInputInitialized && mouse->SetDataFormat(&c_dfDIMouse2) < 0)
    {
        directInputInitialized = false;
    }
    if (directInputInitialized)
    {
        void *hwnd = GameWindow(EclipseGame::Get())->vf10();
        if (mouse->SetCooperativeLevel(hwnd, 6) < 0)
        {
            directInputInitialized = false;
        }
    }
    if (directInputInitialized)
    {
        dipdw.dwData = 0x400;
        if (mouse->SetProperty((void *)1, &dipdw) < 0)
        {
            directInputInitialized = false;
        }
    }

    RefreshDeviceStates();
    unsigned int key;
    lastPressTime.entries[key = 0xc] = 0;
    lastPressTime.entries[key = 0xd] = 0;
    lastPressTime.entries[key = 0xe] = 0;
    lastPressTime.entries[key = 0xf] = 0;
    lastPressTime.entries[key = 0x10] = 0;
    lastPressTime.entries[key = 0x11] = 0;
    lastPressTime.entries[key = 0x12] = 0;
    lastPressTime.entries[key = 0x13] = 0;
    lastPressTime.entries[key = 0] = 0;
    lastPressTime.entries[key = 4] = 0;
    lastPressTime.entries[key = 8] = 0;
}

// FUNCTION: 0x0087FC00
ECInput::RawInputWin32::~RawInputWin32()
{
    if (keyboard)
    {
        keyboard->Unacquire();
        keyboard->Release();
    }
    if (mouse)
    {
        mouse->Unacquire();
        mouse->Release();
    }
    if (directInput)
    {
        directInput->Release();
    }
}

// FUNCTION: 0x0087FCF0
void ECInput::RawInputWin32::PollKeyboard(ECBase::ECDynArray<Event> *param_1)
{
    bool flag = false;
    unsigned int count = 0xffffffff;
    if (pendingEventSet)
    {
        param_1->push_back(pendingEvent);
        pendingEventSet = false;
    }
    if (keyboard != 0 && directInputInitialized)
    {
        int hr = keyboard->GetDeviceData(0x14, 0, &count, 1);
        if (hr >= 0)
        {
            if (count > 0)
            {
                Entry20 *p = new Entry20[count];

                hr = keyboard->GetDeviceData(0x14, p, &count, 0);
                unsigned int *scanBase = (unsigned int *)p;

                if (hr >= 0 && !skipKeyboardRead)
                {
                    flag = true;
                    unsigned int mask = GetModifierMask();
                    unsigned int i = 0;
                    if (count > 0)
                    {
                        unsigned char *state = keyboardState;
                        unsigned int *scan = scanBase;
                        do
                        {
                            if (!(unsigned char)IsModifierScancode((int *)scan))
                            {
                                if ((scan[1] & 0x80) != 0)
                                {
                                    unsigned int index = scan[0];
                                    InputWord st;
                                    unsigned int code;
                                    state[index] = 0x80;
                                    code = 0x20000;
                                    st.SetKeyboard(&code);
                                    unsigned int word0 = scan[0];
                                    InputWord kw;
                                    param_1->push_back(
                                        ECInput::Event(kw.MakeKeyboard(&word0, &mask), &st.value, scan[2], scan[3]));
                                }
                                else
                                {
                                    state[scan[0]] = 0;
                                    unsigned int word0 = scan[0];
                                    InputWord st;
                                    unsigned int code = 0x10000;
                                    InputWord kw;
                                    param_1->push_back(ECInput::Event(kw.MakeKeyboard(&word0, &mask),
                                                                      st.SetKeyboard(&code), scan[2], scan[3]));
                                }
                            }
                            else
                            {
                                if (scan[1] & 0x80)
                                    state[scan[0]] = 0x80;
                                else
                                    state[scan[0]] = 0;
                                unsigned int m = GetModifierMask();
                                EmitKeyReleases(mask, param_1);
                                EmitKeyPresses(m, param_1);
                                mask = m;
                            }
                            ++i;
                            scan += 5;
                        } while (i < count);
                    }
                }
                if (p != 0)
                {
                    delete[] p;
                }
            }
            else
            {
                flag = true;
            }
            skipKeyboardRead = false;
            if (flag)
            {
                return;
            }
        }
        ReleaseHeldKeys(param_1);
        if (hr == (int)0x8007000c || hr == (int)0x8007001e)
        {
            keyboard->Acquire();
        }
    }
}

#define INPUTWORD_SET_MOUSE(obj, val)                                                                                  \
    ((obj).SetMouse(&static_cast<const unsigned int &>(static_cast<unsigned int>(val))))

// FUNCTION: 0x0087FF40
void RawInputWin32::ReadMouse(ECBase::ECDynArray<Event> *events)
{
    unsigned count = -1;
    unsigned modifiers = GetModifierMask();

    if (const_cast<int &>(cursorX) != const_cast<int &>(previousCursorX))
    {
        AppendEvent(events, Event(InputWord().MakeAxis(0u), InputWord().MakeAxis(0x10000), 0, 0));
    }
    if (const_cast<int &>(cursorY) != const_cast<int &>(previousCursorY))
    {
        AppendEvent(events, Event(InputWord().MakeAxis(1), InputWord().MakeAxis(0x10000), 0, 0));
    }
    const_cast<int &>(previousCursorX) = const_cast<int &>(cursorX);
    const_cast<int &>(previousCursorY) = const_cast<int &>(cursorY);

    if (!cursorInside)
    {
        count = -1;
        mouse->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), 0, &count, 0);
        return;
    }
    if (mouse && directInputInitialized)
    {
        if (modifiers != previousMouseModifiers)
        {
            EmitMouseButtonReleases(previousMouseModifiers, events);
            EmitMouseButtonPresses(modifiers, events);
        }
        previousMouseModifiers = modifiers;
        count = -1;
        HRESULT hr = mouse->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), 0, &count, 1);
        if (hr >= 0)
        {
            if (count > 0)
            {
                DIDEVICEOBJECTDATA *data = new DIDEVICEOBJECTDATA[count];
                if (mouse->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), data, &count, 0) >= 0)
                {
                    bool sawX = false, sawY = false;
                    unsigned i = 0;
                    for (; i < count; ++i)
                    {
                        DIDEVICEOBJECTDATA &record = data[i];
                        if (record.dwOfs == 0)
                        {
                            const_cast<int &>(mouseX) += record.dwData;
                            sawX = true;
                        }
                        else if (record.dwOfs == 4)
                        {
                            mouseY += record.dwData;
                            sawY = true;
                        }
                        else if (record.dwOfs == 8)
                        {
                            int clicks = static_cast<int>(record.dwData) / WHEEL_DELTA;
                            if (clicks > 0)
                            {
                                for (int click = 0; click < clicks; ++click)
                                {
                                    AppendEvent(events, Event(InputWord().MakeMouse(22, 0),
                                                              INPUTWORD_SET_MOUSE(InputWord(), 0x50000),
                                                              record.dwTimeStamp, record.dwSequence));
                                }
                            }
                            else
                            {
                                clicks = -clicks;
                                for (int click = 0; click < clicks; ++click)
                                {
                                    AppendEvent(events, Event(InputWord().MakeMouse(23, 0),
                                                              INPUTWORD_SET_MOUSE(InputWord(), 0x50000),
                                                              record.dwTimeStamp, record.dwSequence));
                                }
                            }
                        }
                        else
                        {
                            unsigned buttonCode = record.dwOfs;
                            if (g_ClientOptions->swapMouseButtons.Get())
                            {
                                if (buttonCode == 12)
                                    buttonCode = 13;
                                else if (buttonCode == 13)
                                    buttonCode = 12;
                            }
                            if (record.dwData & 0x80)
                            {
                                unsigned timestamp = record.dwTimeStamp;
                                if (timestamp - lastPressTime.entries[record.dwOfs] < 200)
                                {
                                    lastPressTime.entries[record.dwOfs] = 0;
                                    AppendEvent(events, Event(InputWord().MakeMouse(buttonCode, modifiers),
                                                              INPUTWORD_SET_MOUSE(InputWord(), 0x30000),
                                                              record.dwTimeStamp, record.dwSequence));
                                }
                                else
                                {
                                    lastPressTime.entries[record.dwOfs] = timestamp;
                                    AppendEvent(events, Event(InputWord().MakeMouse(buttonCode, modifiers),
                                                              INPUTWORD_SET_MOUSE(InputWord(), 0x20000),
                                                              record.dwTimeStamp, record.dwSequence));
                                }
                            }
                            else
                            {
                                AppendEvent(events, Event(InputWord().MakeMouse(buttonCode, modifiers),
                                                          INPUTWORD_SET_MOUSE(InputWord(), 0x10000), record.dwTimeStamp,
                                                          record.dwSequence));
                            }
                        }
                    }
                    // The executable uses the index just past the last returned record
                    // here.
                    if (sawX)
                    {
                        AppendEvent(events,
                                    Event(InputWord().MakeMouse(20, 0), INPUTWORD_SET_MOUSE(InputWord(), 0x40000),
                                          data[i].dwTimeStamp, data[i].dwSequence));
                    }
                    if (sawY)
                    {
                        AppendEvent(events,
                                    Event(InputWord().MakeMouse(21, 0), INPUTWORD_SET_MOUSE(InputWord(), 0x40000),
                                          data[i].dwTimeStamp, data[i].dwSequence));
                    }
                }
                if (data)
                    delete[] data;
            }
        }
        else
        {
            ReleaseHeldMouseButtons(events);
            if ((hr == (HRESULT)0x8007000c || hr == (HRESULT)0x8007001e) && mouse->Acquire() == 0)
            {
                count = -1;
                mouse->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), 0, &count, 0);
            }
        }
    }
}

// FUNCTION: 0x008804F0
void ECInput::RawInputWin32::Poll(void *arg)
{
    mouseX = 0;
    mouseY = 0;
    PollKeyboard((ECBase::ECDynArray<Event> *)arg);
    ReadMouse((ECBase::ECDynArray<Event> *)arg);
    RefreshDeviceStates();
}

// FUNCTION: 0x00880520
ECInput::Event::Event(unsigned int *word, unsigned int *state, unsigned int timestamp, unsigned int sequence)
    : key(word, state)
{
    this->timestamp = timestamp;
    this->sequence = sequence;
}

// FUNCTION: 0x00880550
InputMapper::KeyWord ECInput::Event::GetKeyWord() const
{
    return key;
}

// Defined here (away from InputMapper.cpp's noinline std::vector<Messages::Message *>::_Tidy)
// so it matches the folded ECBase::ECDynArray<PRCDownloadingContent*>::DeleteAll (0x004AC7F0) byte-for-byte.
template <> inline __declspec(noinline) void ECBase::ECDynArray<Messages::Message *>::DeleteAll(bool freeStorage)
{
    unsigned int count = this->size();
    for (unsigned int i = 0; i < count; ++i)
    {
        delete ElementAt(i);
    }
    if (freeStorage)
    {
        this->clear();
        std::vector<Messages::Message *>().swap(*this);
    }
    else
    {
        this->resize(0, 0);
    }
}

// FUNCTION: 0x00AD3E90 `dynamic initializer for 'DAT_00c3b434''
// FUNCTION: 0x00AD8D70 `dynamic atexit destructor for 'DAT_00c3b434''
MapWithDescriptor DAT_00c3b434((LocString()));
// FUNCTION: 0x00AD3EC0 `dynamic initializer for 'DAT_00c3b46c''
// FUNCTION: 0x00AD8D80 `dynamic atexit destructor for 'DAT_00c3b46c''
MapWithDescriptor DAT_00c3b46c((LocString()));
// FUNCTION: 0x00AD3EF0 `dynamic initializer for 'DAT_00c3b4a4''
// FUNCTION: 0x00AD8D90 `dynamic atexit destructor for 'DAT_00c3b4a4''
MapWithDescriptor DAT_00c3b4a4((LocString()));
// FUNCTION: 0x00AD3F20 `dynamic initializer for 'DAT_00c3b4dc''
// FUNCTION: 0x00AD8DA0 `dynamic atexit destructor for 'DAT_00c3b4dc''
MapWithDescriptor DAT_00c3b4dc((LocString()));
