#pragma once
#include <windows.h>
#include "IRawInput.h"
#include "InputWord.h"
#include "Input/StateAnswer.h"
#include "Event.h"
#include "ECBase/ECDynArray.h"
#include "Map.h"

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

class IDirectInputDevice8
{
  public:
    virtual int __stdcall QueryInterface(void *riid, void **out);
    virtual unsigned __stdcall AddRef();
    virtual unsigned __stdcall Release();
    virtual int __stdcall GetCapabilities(void *caps);
    virtual int __stdcall EnumObjects(void *callback, void *ref, unsigned flags);
    virtual int __stdcall GetProperty(void *guid, void *prop);
    virtual int __stdcall SetProperty(void *guid, void *prop);
    virtual int __stdcall Acquire();
    virtual int __stdcall Unacquire();
    virtual int __stdcall GetDeviceState(unsigned cbData, void *data);
    virtual int __stdcall GetDeviceData(unsigned cbObjectData, void *rgdod, unsigned *pdwInOut, unsigned dwFlags);
    virtual int __stdcall SetDataFormat(const void *lpdf);
    virtual int __stdcall SetEventNotification(void *hEvent);
    virtual int __stdcall SetCooperativeLevel(void *hwnd, unsigned dwFlags);
};

class IDirectInput8
{
  public:
    virtual int __stdcall QueryInterface(void *riid, void **out);
    virtual unsigned __stdcall AddRef();
    virtual unsigned __stdcall Release();
    virtual int __stdcall CreateDevice(const void *rguid, IDirectInputDevice8 **lplpDirectInputDevice, void *pUnkOuter);
};

class RawInputWin32 : public IRawInput
{
  public:
    RawInputWin32();
    virtual ~RawInputWin32();
    virtual void Poll(void *sink);
    virtual void GetInputState(unsigned int *word, Input::StateAnswer *out);
    virtual bool Acquire();
    void SetPendingEvent(Event event) // 0x00413840
    {
        pendingEvent = event;
        pendingEventSet = true;
    }
    void RefreshDeviceStates();
    __declspec(noinline) bool IsScancodeDown(int *scancode);
    void QueryAxisState(unsigned int *word, Input::StateAnswer *answer);
    void SetHeldCursorPoint(void *point);
    int IsModifierScancode(int *scancode);
    unsigned int GetModifierMask();
    bool IsKeyDown(unsigned int *word);
    void IsKeyDownWithModifiers(unsigned int *word, Input::StateAnswer *answer);
    void QueryMouseState(unsigned int *word, Input::StateAnswer *out);
    void AddTypedCharacter(TypedCharacter character);
    void QueueEvent(WindowKeyEvent event);
    // SendKeysAndText copies these buffers through the folded member-address getters.
    __declspec(noinline) const ECBase::ECDynArray<TypedCharacter> &GetTypedCharacters() const // 0x0053CBD0
    {
        return typedCharacters;
    }
    __declspec(noinline) const ECBase::ECDynArray<WindowKeyEvent> &GetWindowKeyEvents() const // 0x0087DE40
    {
        return windowKeyEvents;
    }
    void ClearTypedInput();
    void ReleaseHeldKeys(void *sink);
    void ReleaseHeldMouseButtons(ECBase::ECDynArray<Event> *events);
    void EmitKeyReleases(unsigned int mask, void *sink);
    void EmitKeyPresses(unsigned int mask, void *sink);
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
    IDirectInput8 *directInput;
    IDirectInputDevice8 *keyboard;
    IDirectInputDevice8 *mouse;
    bool directInputInitialized;
    bool skipKeyboardRead;
    bool pendingEventSet;
    Event pendingEvent;
    bool keyboardOk;
    unsigned char keyboardState[0x100];
    char pad13D[3];
    ECBase::ECDynArray<TypedCharacter> typedCharacters; // +0x140
    ECBase::ECDynArray<WindowKeyEvent> windowKeyEvents; // +0x150
    Map<unsigned int, unsigned int> lastPressTime;      // +0x160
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
