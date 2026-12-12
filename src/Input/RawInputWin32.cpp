// The original translation unit of the object 0x0087DD90..0x00880570 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Math/MathEpsilon.h"
#include "Math/MathPi.h"
#include "MapWithDescriptor.h"
#include "ECInput/RawInputWin32.h"
#include "CClientOptions.h"
#include "Eclipse/PlatformWin32.h"
#include "EclipseGame.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"

extern CClientOptions *g_ClientOptions;

#define BTN(n)                                                                                                         \
    if ((mouseState.rgbButtons[n] & 0x80) && w->GetModifiers() == mask)                                                \
        a->SetBool(true);                                                                                              \
    else                                                                                                               \
        a->SetBool(false);

using namespace ECInput;

inline void AppendEvent(ECBase::ECDynArray<Event> *events, const Event &event)
{
    events->push_back(event);
}

// DirectInput's own data comes from dinput.h (dxguid.lib, dinput8.lib; the exe holds the interface and device
// GUIDs and the keyboard and mouse data formats at 0x00B47EA4, 0x00B47E44, 0x00B47E54, 0x00B47E2C, 0x00B47C24)

inline Eclipse::IPlatform *GameWindow(const EclipseGame *game)
{
    return game->platform;
}

// FUNCTION: 0x0087DD90 ECInput::IRawInput::~IRawInput

// FUNCTION: 0x0087DDC0
void ECInput::RawInputWin32::RefreshDeviceStates()
{
    HRESULT hr = keyboard->GetDeviceState(sizeof(keyboardState), keyboardState);
    bool ok = hr >= 0;
    keyboardOk = ok;
    if (!ok && (hr == DIERR_NOTACQUIRED || hr == DIERR_INPUTLOST))
    {
        keyboard->Acquire();
    }
    hr = mouse->GetDeviceState(sizeof(mouseState), &mouseState);
    ok = hr >= 0;
    mouseOk = ok;
    if (!ok && (hr == DIERR_NOTACQUIRED || hr == DIERR_INPUTLOST))
    {
        mouse->Acquire();
    }
}

// FUNCTION: 0x0087DE40
ECBase::ECString *GraphicsStructures::ObjectNodeEmitterBlueprint::GetSemanticName()
{
    return &wsB;
}

const ECBase::ECDynArray<ECInput::TypedCharacter> &ECInput::RawInputWin32::GetTypedCharacters() const
{
    return typedCharacters;
}

const ECBase::ECDynArray<ECInput::WindowKeyEvent> &ECInput::RawInputWin32::GetWindowKeyEvents() const
{
    return windowKeyEvents;
}

// FUNCTION: 0x0087DE50
bool ECInput::RawInputWin32::IsScancodeDown(const DWORD &scancode)
{
    unsigned int v = keyboardState[scancode];
    return (v >> 7) & 1;
}

// FUNCTION: 0x0087DE70
void ECInput::RawInputWin32::QueryAxisState(InputWord *word, Input::StateAnswer *answer)
{
    InputWord axis[2];
    axis[0].MakeAxis(0u);
    if (word->value == axis[1].CopyDword(&axis[0])->value)
    {
        answer->SetInt(cursorX);
        return;
    }
    axis[0].MakeAxis(1u);
    if (word->value == axis[1].CopyDword(&axis[0])->value)
    {
        answer->SetInt(cursorY);
    }
}

// FUNCTION: 0x0087DF00
void ECInput::RawInputWin32::SetHeldCursorPoint(const POINT &point)
{
    cursorX = point.x;
    cursorY = point.y;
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
bool ECInput::RawInputWin32::IsModifierScancode(const DWORD &scancode)
{
    return scancode == DIK_RSHIFT || scancode == DIK_LSHIFT || scancode == DIK_RMENU || scancode == DIK_LMENU ||
           scancode == DIK_RCONTROL || scancode == DIK_LCONTROL;
}

// FUNCTION: 0x0087DFA0
unsigned int ECInput::RawInputWin32::GetModifierMask()
{
    DWORD sc = DIK_RSHIFT;
    unsigned int shiftMask;
    unsigned int altMask;
    unsigned int controlMask;
    if (IsScancodeDown(sc) || (sc = DIK_LSHIFT, IsScancodeDown(sc)))
    {
        shiftMask = 0x100000;
    }
    else
    {
        shiftMask = 0;
    }
    sc = DIK_RMENU;
    if (IsScancodeDown(sc) || (sc = DIK_LMENU, IsScancodeDown(sc)))
    {
        altMask = 0x400000;
    }
    else
    {
        altMask = 0;
    }
    sc = DIK_RCONTROL;
    if (IsScancodeDown(sc) || (sc = DIK_LCONTROL, IsScancodeDown(sc)))
    {
        controlMask = 0x200000;
    }
    else
    {
        controlMask = 0;
    }
    return controlMask | altMask | shiftMask;
}

// FUNCTION: 0x0087E050
bool ECInput::RawInputWin32::IsKeyDown(InputWord *word)
{
    DWORD scancode;
    {
        InputWord key = *word;
        scancode = key.GetCode();
    }
    return IsScancodeDown(scancode);
}

// FUNCTION: 0x0087E080
void ECInput::RawInputWin32::IsKeyDownWithModifiers(InputWord *word, Input::StateAnswer *answer)
{
    unsigned int mask = GetModifierMask();
    {
        InputWord key = *word;
        if (key.GetCode() != 0)
        {
            if (!IsKeyDown(word))
                return;
        }
    }
    bool down = word->GetModifiers() == mask;
    answer->SetBool(down);
}

// FUNCTION: 0x0087E0E0
void ECInput::RawInputWin32::QueryMouseState(InputWord *word, Input::StateAnswer *out)
{
    if (!mouseOk)
        return;
    InputWord *w = word;
    Input::StateAnswer *a = out;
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
    if (c1 == (g_ClientOptions->swapMouseButtons.Get() != 0) + DIMOFS_BUTTON0)
    {
        BTN(0)
    }
    unsigned int c2 = w->GetCode();
    if (c2 == (g_ClientOptions->swapMouseButtons.Get() ? DIMOFS_BUTTON0 : DIMOFS_BUTTON1))
    {
        BTN(1)
    }
    if (w->GetCode() == DIMOFS_BUTTON2)
    {
        BTN(2)
    }
    if (w->GetCode() == DIMOFS_BUTTON3)
    {
        BTN(3)
    }
    if (w->GetCode() == DIMOFS_BUTTON4)
    {
        BTN(4)
    }
    if (w->GetCode() == DIMOFS_BUTTON5)
    {
        BTN(5)
    }
    if (w->GetCode() == DIMOFS_BUTTON6)
    {
        BTN(6)
    }
    if (w->GetCode() == DIMOFS_BUTTON7)
    {
        BTN(7)
    }
}

// FUNCTION: 0x0087E350
void ECInput::RawInputWin32::GetInputState(InputWord *word, Input::StateAnswer *out)
{
    switch (word->value & 0xf0000000)
    {
    case 0x10000000:
        IsKeyDownWithModifiers(word, out);
        return;
    case 0x20000000:
        QueryMouseState(word, out);
        return;
    case 0x30000000:
        QueryAxisState(word, out);
        return;
    }
}

// FUNCTION: 0x0087E9F0 ECBase::ECDynArray<ECInput::TypedCharacter>::ReserveIfAboveSize

// FUNCTION: 0x0087EA20 ECBase::ECDynArray<ECInput::WindowKeyEvent>::ReserveIfAboveSize

// FUNCTION: 0x0087EBD0 std::vector<ECInput::Event>::push_back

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
void ECInput::RawInputWin32::ReleaseHeldKeys(ECBase::ECDynArray<Event> *events)
{
    unsigned int mask = GetModifierMask();
    unsigned int cur = 0;
    DWORD code = cur;
    unsigned int state;
    do
    {
        if (!IsModifierScancode(code))
        {
            if (IsScancodeDown(code))
            {
                InputWord a;
                InputWord b;
                state = 0x10000;
                code = cur;
                events->push_back(Event(b.MakeKeyboard(code, mask), a.SetKeyboard(state), 0, 0));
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
    if (mouseState.rgbButtons[0] & 0x80)
    {
        unsigned int state = 0x10000;
        char c = g_ClientOptions->swapMouseButtons.Get();
        unsigned int code = (c != 0) + DIMOFS_BUTTON0;
        vec->push_back(ECInput::Event(InputWord().MakeMouse(code, mods), InputWord().SetMouse(state), 0, 0));
        mouseState.rgbButtons[0] = 0;
    }
    if (mouseState.rgbButtons[1] & 0x80)
    {
        unsigned int state = 0x10000;
        char c = g_ClientOptions->swapMouseButtons.Get();
        unsigned int code = (c == 0) + DIMOFS_BUTTON0;
        vec->push_back(ECInput::Event(InputWord().MakeMouse(code, mods), InputWord().SetMouse(state), 0, 0));
        mouseState.rgbButtons[1] = 0;
    }
    if (mouseState.rgbButtons[2] & 0x80)
    {
        unsigned int state = 0x10000;
        unsigned int code = DIMOFS_BUTTON2;
        vec->push_back(ECInput::Event(InputWord().MakeMouse(code, mods), InputWord().SetMouse(state), 0, 0));
        mouseState.rgbButtons[2] = 0;
    }
    if (mouseState.rgbButtons[3] & 0x80)
    {
        unsigned int state = 0x10000;
        unsigned int code = DIMOFS_BUTTON3;
        vec->push_back(ECInput::Event(InputWord().MakeMouse(code, mods), InputWord().SetMouse(state), 0, 0));
        mouseState.rgbButtons[3] = 0;
    }
    if (mouseState.rgbButtons[4] & 0x80)
    {
        unsigned int state = 0x10000;
        unsigned int code = DIMOFS_BUTTON4;
        vec->push_back(ECInput::Event(InputWord().MakeMouse(code, mods), InputWord().SetMouse(state), 0, 0));
        mouseState.rgbButtons[4] = 0;
    }
    if (mouseState.rgbButtons[5] & 0x80)
    {
        unsigned int state = 0x10000;
        unsigned int code = DIMOFS_BUTTON5;
        vec->push_back(ECInput::Event(InputWord().MakeMouse(code, mods), InputWord().SetMouse(state), 0, 0));
        mouseState.rgbButtons[5] = 0;
    }
    if (mouseState.rgbButtons[6] & 0x80)
    {
        unsigned int state = 0x10000;
        unsigned int code = DIMOFS_BUTTON6;
        vec->push_back(ECInput::Event(InputWord().MakeMouse(code, mods), InputWord().SetMouse(state), 0, 0));
        mouseState.rgbButtons[6] = 0;
    }
    if (mouseState.rgbButtons[7] & 0x80)
    {
        unsigned int state = 0x10000;
        unsigned int code = DIMOFS_BUTTON7;
        vec->push_back(ECInput::Event(InputWord().MakeMouse(code, mods), InputWord().SetMouse(state), 0, 0));
        mouseState.rgbButtons[7] = 0;
    }
}

// FUNCTION: 0x0087F210
void ECInput::RawInputWin32::EmitKeyReleases(unsigned int mask, ECBase::ECDynArray<Event> *events)
{
    unsigned int state;
    unsigned int i = 0;
    DWORD scancode = i;
    do
    {
        if (!IsModifierScancode(scancode))
        {
            if (IsScancodeDown(scancode))
            {
                state = 0x10000;
                scancode = i;
                InputWord wordA;
                InputWord wordB;
                events->push_back(Event(wordB.MakeKeyboard(scancode, mask), wordA.SetKeyboard(state), 0, 0));
            }
        }
        i += 1;
        scancode = i;
    } while (i < 0x100);
}

// FUNCTION: 0x0087F2A0
void ECInput::RawInputWin32::EmitKeyPresses(unsigned int mask, ECBase::ECDynArray<Event> *events)
{
    unsigned int state;
    unsigned int i = 0;
    DWORD scancode = i;
    do
    {
        if (!IsModifierScancode(scancode))
        {
            if (IsScancodeDown(scancode))
            {
                state = 0x20000;
                scancode = i;
                InputWord wordA;
                InputWord wordB;
                events->push_back(Event(wordB.MakeKeyboard(scancode, mask), wordA.SetKeyboard(state), 0, 0));
            }
        }
        i += 1;
        scancode = i;
    } while (i < 0x100);
}

// FUNCTION: 0x0087F330
void ECInput::RawInputWin32::EmitMouseButtonReleases(unsigned int mask, ECBase::ECDynArray<Event> *events)
{
    if (mouseState.rgbButtons[0] & 0x80)
    {
        unsigned int state = 0x10000;
        unsigned int buttonCode = (g_ClientOptions->swapMouseButtons.Get() != 0) + DIMOFS_BUTTON0;
        InputWord a, b;
        AppendEvent(events, Event(b.MakeMouse(buttonCode, mask), a.SetMouse(state), 0, 0));
    }
    if (mouseState.rgbButtons[1] & 0x80)
    {
        unsigned int state = 0x10000;
        unsigned int buttonCode = DIMOFS_BUTTON0 + (g_ClientOptions->swapMouseButtons.Get() == 0);
        InputWord a, b;
        AppendEvent(events, Event(a.MakeMouse(buttonCode, mask), b.SetMouse(state), 0, 0));
    }
    if (mouseState.rgbButtons[2] & 0x80)
    {
        unsigned int state = 0x10000;
        unsigned int buttonCode = DIMOFS_BUTTON2;
        InputWord a, b;
        AppendEvent(events, Event(a.MakeMouse(buttonCode, mask), b.SetMouse(state), 0, 0));
    }
    if (mouseState.rgbButtons[3] & 0x80)
    {
        unsigned int state = 0x10000;
        unsigned int buttonCode = DIMOFS_BUTTON3;
        InputWord a, b;
        AppendEvent(events, Event(a.MakeMouse(buttonCode, mask), b.SetMouse(state), 0, 0));
    }
    if (mouseState.rgbButtons[4] & 0x80)
    {
        unsigned int state = 0x10000;
        unsigned int buttonCode = DIMOFS_BUTTON4;
        InputWord a, b;
        AppendEvent(events, Event(a.MakeMouse(buttonCode, mask), b.SetMouse(state), 0, 0));
    }
    if (mouseState.rgbButtons[5] & 0x80)
    {
        unsigned int state = 0x10000;
        unsigned int buttonCode = DIMOFS_BUTTON5;
        InputWord a, b;
        AppendEvent(events, Event(a.MakeMouse(buttonCode, mask), b.SetMouse(state), 0, 0));
    }
    if (mouseState.rgbButtons[6] & 0x80)
    {
        unsigned int state = 0x10000;
        unsigned int buttonCode = DIMOFS_BUTTON6;
        InputWord a, b;
        AppendEvent(events, Event(a.MakeMouse(buttonCode, mask), b.SetMouse(state), 0, 0));
    }
    if (mouseState.rgbButtons[7] & 0x80)
    {
        unsigned int state = 0x10000;
        unsigned int buttonCode = DIMOFS_BUTTON7;
        InputWord a, b;
        AppendEvent(events, Event(a.MakeMouse(buttonCode, mask), b.SetMouse(state), 0, 0));
    }
}

// FUNCTION: 0x0087F5E0
void ECInput::RawInputWin32::EmitMouseButtonPresses(unsigned int mask, ECBase::ECDynArray<Event> *events)
{
    if (mouseState.rgbButtons[0] & 0x80)
    {
        unsigned int state = 0x20000;
        unsigned int buttonCode = (g_ClientOptions->swapMouseButtons.Get() != 0) + DIMOFS_BUTTON0;
        InputWord a, b;
        AppendEvent(events, Event(b.MakeMouse(buttonCode, mask), a.SetMouse(state), 0, 0));
    }
    if (mouseState.rgbButtons[1] & 0x80)
    {
        unsigned int state = 0x20000;
        unsigned int buttonCode = DIMOFS_BUTTON0 + (g_ClientOptions->swapMouseButtons.Get() == 0);
        InputWord a, b;
        AppendEvent(events, Event(a.MakeMouse(buttonCode, mask), b.SetMouse(state), 0, 0));
    }
    if (mouseState.rgbButtons[2] & 0x80)
    {
        unsigned int state = 0x20000;
        unsigned int buttonCode = DIMOFS_BUTTON2;
        InputWord a, b;
        AppendEvent(events, Event(a.MakeMouse(buttonCode, mask), b.SetMouse(state), 0, 0));
    }
    if (mouseState.rgbButtons[3] & 0x80)
    {
        unsigned int state = 0x20000;
        unsigned int buttonCode = DIMOFS_BUTTON3;
        InputWord a, b;
        AppendEvent(events, Event(a.MakeMouse(buttonCode, mask), b.SetMouse(state), 0, 0));
    }
    if (mouseState.rgbButtons[4] & 0x80)
    {
        unsigned int state = 0x20000;
        unsigned int buttonCode = DIMOFS_BUTTON4;
        InputWord a, b;
        AppendEvent(events, Event(a.MakeMouse(buttonCode, mask), b.SetMouse(state), 0, 0));
    }
    if (mouseState.rgbButtons[5] & 0x80)
    {
        unsigned int state = 0x20000;
        unsigned int buttonCode = DIMOFS_BUTTON5;
        InputWord a, b;
        AppendEvent(events, Event(a.MakeMouse(buttonCode, mask), b.SetMouse(state), 0, 0));
    }
    if (mouseState.rgbButtons[6] & 0x80)
    {
        unsigned int state = 0x20000;
        unsigned int buttonCode = DIMOFS_BUTTON6;
        InputWord a, b;
        AppendEvent(events, Event(a.MakeMouse(buttonCode, mask), b.SetMouse(state), 0, 0));
    }
    if (mouseState.rgbButtons[7] & 0x80)
    {
        unsigned int state = 0x20000;
        unsigned int buttonCode = DIMOFS_BUTTON7;
        InputWord a, b;
        AppendEvent(events, Event(a.MakeMouse(buttonCode, mask), b.SetMouse(state), 0, 0));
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

    HINSTANCE hInst = static_cast<Eclipse::PlatformWin32 *>(EclipseGame::Get()->platform)->instanceHandle;
    if (DirectInput8Create(hInst, DIRECTINPUT_VERSION, IID_IDirectInput8W, (void **)&directInput, 0) < 0)
    {
        directInputInitialized = false;
    }

    DIPROPDWORD dipdw;
    dipdw.diph.dwSize = sizeof(DIPROPDWORD);
    dipdw.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    dipdw.diph.dwObj = 0;
    dipdw.diph.dwHow = DIPH_DEVICE;
    dipdw.dwData = 0x400;

    if (directInputInitialized && directInput->CreateDevice(GUID_SysKeyboard, &keyboard, 0) < 0)
    {
        directInputInitialized = false;
    }
    if (directInputInitialized && keyboard->SetDataFormat(&c_dfDIKeyboard) < 0)
    {
        directInputInitialized = false;
    }
    if (directInputInitialized)
    {
        HWND__ *hwnd = GameWindow(EclipseGame::Get())->vf10();
        if (keyboard->SetCooperativeLevel(hwnd, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND) < 0)
        {
            directInputInitialized = false;
        }
    }
    if (directInputInitialized && keyboard->SetProperty(DIPROP_BUFFERSIZE, &dipdw.diph) < 0)
    {
        directInputInitialized = false;
    }
    if (directInputInitialized && directInput->CreateDevice(GUID_SysMouse, &mouse, 0) < 0)
    {
        directInputInitialized = false;
    }
    if (directInputInitialized && mouse->SetDataFormat(&c_dfDIMouse2) < 0)
    {
        directInputInitialized = false;
    }
    if (directInputInitialized)
    {
        HWND__ *hwnd = GameWindow(EclipseGame::Get())->vf10();
        if (mouse->SetCooperativeLevel(hwnd, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND) < 0)
        {
            directInputInitialized = false;
        }
    }
    if (directInputInitialized)
    {
        dipdw.dwData = 0x400;
        if (mouse->SetProperty(DIPROP_BUFFERSIZE, &dipdw.diph) < 0)
        {
            directInputInitialized = false;
        }
    }

    RefreshDeviceStates();
    DWORD key;
    lastPressTime.entries[key = DIMOFS_BUTTON0] = 0;
    lastPressTime.entries[key = DIMOFS_BUTTON1] = 0;
    lastPressTime.entries[key = DIMOFS_BUTTON2] = 0;
    lastPressTime.entries[key = DIMOFS_BUTTON3] = 0;
    lastPressTime.entries[key = DIMOFS_BUTTON4] = 0;
    lastPressTime.entries[key = DIMOFS_BUTTON5] = 0;
    lastPressTime.entries[key = DIMOFS_BUTTON6] = 0;
    lastPressTime.entries[key = DIMOFS_BUTTON7] = 0;
    lastPressTime.entries[key = DIMOFS_X] = 0;
    lastPressTime.entries[key = DIMOFS_Y] = 0;
    lastPressTime.entries[key = DIMOFS_Z] = 0;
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
void ECInput::RawInputWin32::PollKeyboard(ECBase::ECDynArray<Event> *events)
{
    bool flag = false;
    DWORD count = 0xffffffff;
    if (pendingEventSet)
    {
        events->push_back(pendingEvent);
        pendingEventSet = false;
    }
    if (keyboard != 0 && directInputInitialized)
    {
        HRESULT hr = keyboard->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), 0, &count, DIGDD_PEEK);
        if (hr >= 0)
        {
            if (count > 0)
            {
                DIDEVICEOBJECTDATA *p = new DIDEVICEOBJECTDATA[count];

                hr = keyboard->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), p, &count, 0);

                if (hr >= 0 && !skipKeyboardRead)
                {
                    flag = true;
                    unsigned int mask = GetModifierMask();
                    unsigned int i = 0;
                    if (count > 0)
                    {
                        char *state = keyboardState;
                        DIDEVICEOBJECTDATA *scan = p;
                        do
                        {
                            if (!IsModifierScancode(scan->dwOfs))
                            {
                                if ((scan->dwData & 0x80) != 0)
                                {
                                    unsigned int index = scan->dwOfs;
                                    InputWord st;
                                    unsigned int code;
                                    state[index] = 0x80;
                                    code = 0x20000;
                                    st.SetKeyboard(code);
                                    unsigned int word0 = scan->dwOfs;
                                    InputWord kw;
                                    events->push_back(ECInput::Event(kw.MakeKeyboard(word0, mask), &st,
                                                                     scan->dwTimeStamp, scan->dwSequence));
                                }
                                else
                                {
                                    state[scan->dwOfs] = 0;
                                    unsigned int word0 = scan->dwOfs;
                                    InputWord st;
                                    unsigned int code = 0x10000;
                                    InputWord kw;
                                    events->push_back(ECInput::Event(kw.MakeKeyboard(word0, mask), st.SetKeyboard(code),
                                                                     scan->dwTimeStamp, scan->dwSequence));
                                }
                            }
                            else
                            {
                                if (scan->dwData & 0x80)
                                    state[scan->dwOfs] = 0x80;
                                else
                                    state[scan->dwOfs] = 0;
                                unsigned int m = GetModifierMask();
                                EmitKeyReleases(mask, events);
                                EmitKeyPresses(m, events);
                                mask = m;
                            }
                            ++i;
                            ++scan;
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
        ReleaseHeldKeys(events);
        if (hr == DIERR_NOTACQUIRED || hr == DIERR_INPUTLOST)
        {
            keyboard->Acquire();
        }
    }
}

// FUNCTION: 0x0087FF40
void RawInputWin32::ReadMouse(ECBase::ECDynArray<Event> *events)
{
    DWORD count = -1;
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
        HRESULT hr = mouse->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), 0, &count, DIGDD_PEEK);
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
                        if (record.dwOfs == DIMOFS_X)
                        {
                            const_cast<int &>(mouseX) += record.dwData;
                            sawX = true;
                        }
                        else if (record.dwOfs == DIMOFS_Y)
                        {
                            mouseY += record.dwData;
                            sawY = true;
                        }
                        else if (record.dwOfs == DIMOFS_Z)
                        {
                            int clicks = static_cast<int>(record.dwData) / WHEEL_DELTA;
                            if (clicks > 0)
                            {
                                for (int click = 0; click < clicks; ++click)
                                {
                                    AppendEvent(events,
                                                Event(InputWord().MakeMouse(22, 0), InputWord().SetMouse(0x50000),
                                                      record.dwTimeStamp, record.dwSequence));
                                }
                            }
                            else
                            {
                                clicks = -clicks;
                                for (int click = 0; click < clicks; ++click)
                                {
                                    AppendEvent(events,
                                                Event(InputWord().MakeMouse(23, 0), InputWord().SetMouse(0x50000),
                                                      record.dwTimeStamp, record.dwSequence));
                                }
                            }
                        }
                        else
                        {
                            unsigned buttonCode = record.dwOfs;
                            if (g_ClientOptions->swapMouseButtons.Get())
                            {
                                if (buttonCode == DIMOFS_BUTTON0)
                                    buttonCode = DIMOFS_BUTTON1;
                                else if (buttonCode == DIMOFS_BUTTON1)
                                    buttonCode = DIMOFS_BUTTON0;
                            }
                            if (record.dwData & 0x80)
                            {
                                unsigned timestamp = record.dwTimeStamp;
                                if (timestamp - lastPressTime.entries[record.dwOfs] < 200)
                                {
                                    lastPressTime.entries[record.dwOfs] = 0;
                                    AppendEvent(events, Event(InputWord().MakeMouse(buttonCode, modifiers),
                                                              InputWord().SetMouse(0x30000), record.dwTimeStamp,
                                                              record.dwSequence));
                                }
                                else
                                {
                                    lastPressTime.entries[record.dwOfs] = timestamp;
                                    AppendEvent(events, Event(InputWord().MakeMouse(buttonCode, modifiers),
                                                              InputWord().SetMouse(0x20000), record.dwTimeStamp,
                                                              record.dwSequence));
                                }
                            }
                            else
                            {
                                AppendEvent(events, Event(InputWord().MakeMouse(buttonCode, modifiers),
                                                          InputWord().SetMouse(0x10000), record.dwTimeStamp,
                                                          record.dwSequence));
                            }
                        }
                    }
                    // The executable uses the index just past the last returned record
                    // here.
                    if (sawX)
                    {
                        AppendEvent(events, Event(InputWord().MakeMouse(20, 0), InputWord().SetMouse(0x40000),
                                                  data[i].dwTimeStamp, data[i].dwSequence));
                    }
                    if (sawY)
                    {
                        AppendEvent(events, Event(InputWord().MakeMouse(21, 0), InputWord().SetMouse(0x40000),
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
            if ((hr == DIERR_NOTACQUIRED || hr == DIERR_INPUTLOST) && mouse->Acquire() == 0)
            {
                count = -1;
                mouse->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), 0, &count, 0);
            }
        }
    }
}

// FUNCTION: 0x008804F0
void ECInput::RawInputWin32::Poll(ECBase::ECDynArray<Event> *events)
{
    mouseX = 0;
    mouseY = 0;
    PollKeyboard(events);
    ReadMouse(events);
    RefreshDeviceStates();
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
