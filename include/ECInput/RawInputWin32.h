#pragma once
#define DIRECTINPUT_VERSION 0x0800
#include <windows.h>
#include <dinput.h>
#include "IRawInput.h"
#include "InputWord.h"
#include "Input/StateAnswer.h"
#include "Event.h"
#include "ECBase/ECDynArray.h"
#include "Map.h"
struct HWND__;

namespace ECInput
{
// 2-byte character wrapper queued from Win32 WM_CHAR messages for
// ScaleformManager::SendKeysAndText (non-scalar for VC8 _Ptr_cat, so
// std::vector<TypedCharacter> selects _Nonscalar_ptr_iterator_tag helpers).
struct TypedCharacter
{
    wchar_t value;
};

// 16-byte key event queued from Win32 WM_KEYDOWN/WM_KEYUP messages for
// ScaleformManager::SendKeysAndText (distinct from ECInput::Event, which has
// its own s_default at 0x00C3B304). Has an empty default constructor so
// ECDynArray<WindowKeyEvent>(0) (0x0086E860) and Clear(bool) (0x0087ED60)
// pass an uninitialized temporary to std::vector::resize.
struct WindowKeyEvent
{
    WindowKeyEvent()
    {
    }
    unsigned int keyCode;
    unsigned int state;
    unsigned int modifiers;
    unsigned char character;
};

class RawInputWin32 : public IRawInput
{
  public:
    RawInputWin32();
    virtual ~RawInputWin32();
    virtual void Poll(ECBase::ECDynArray<Event> *events);
    virtual void GetInputState(InputWord *word, Input::StateAnswer *out);
    virtual bool Acquire();
    void SetPendingEvent(Event event) // 0x00413840
    {
        pendingEvent = event;
        pendingEventSet = true;
    }
    void RefreshDeviceStates();
    bool IsScancodeDown(const unsigned int &scancode);
    void QueryAxisState(InputWord *word, Input::StateAnswer *answer);
    void SetHeldCursorPoint(void *point);
    bool IsModifierScancode(const unsigned int &scancode);
    unsigned int GetModifierMask();
    bool IsKeyDown(InputWord *word);
    void IsKeyDownWithModifiers(InputWord *word, Input::StateAnswer *answer);
    void QueryMouseState(InputWord *word, Input::StateAnswer *out);
    void AddTypedCharacter(TypedCharacter character);
    void QueueEvent(WindowKeyEvent event);
    // SendKeysAndText copies these buffers through the folded member-address getters.
    const ECBase::ECDynArray<TypedCharacter> &GetTypedCharacters() const; // 0x0053CBD0
    const ECBase::ECDynArray<WindowKeyEvent> &GetWindowKeyEvents() const; // 0x0087DE40
    void ClearTypedInput();
    void ReleaseHeldKeys(ECBase::ECDynArray<Event> *events);
    void ReleaseHeldMouseButtons(ECBase::ECDynArray<Event> *events);
    void EmitKeyReleases(unsigned int mask, ECBase::ECDynArray<Event> *events);
    void EmitKeyPresses(unsigned int mask, ECBase::ECDynArray<Event> *events);
    void EmitMouseButtonReleases(unsigned int mask, ECBase::ECDynArray<Event> *events);
    void EmitMouseButtonPresses(unsigned int mask, ECBase::ECDynArray<Event> *events);
    void PollKeyboard(ECBase::ECDynArray<Event> *events);
    void ReadMouse(ECBase::ECDynArray<Event> *events);

    volatile int cursorX;
    volatile int cursorY;
    volatile int previousCursorX;
    volatile int previousCursorY;
    volatile int mouseX;
    int mouseY;
    IDirectInput8W *directInput;
    IDirectInputDevice8W *keyboard;
    IDirectInputDevice8W *mouse;
    bool directInputInitialized;
    bool skipKeyboardRead;
    bool pendingEventSet;
    Event pendingEvent;
    bool keyboardOk;
    unsigned char keyboardState[0x100];
    char pad13D[3];
    ECBase::ECDynArray<TypedCharacter> typedCharacters; // +0x140
    ECBase::ECDynArray<WindowKeyEvent> windowKeyEvents; // +0x150
    Map<DWORD, DWORD> lastPressTime;                    // +0x160
    int previousMouseModifiers;
    bool cursorInside;
    bool mouseOk;
    char pad17A[2];
    union {
        unsigned char mouseState[0x14];
        struct
        {
            int mouseStateX, mouseStateY, mouseStateZ;
            unsigned char mouseButtons[8];
        };
    };
};

} // namespace ECInput
