#include <windows.h>

namespace Input {
class DeviceStates {
public:
    static void* Get();
    void* GetRawInputDevice();
};
}

namespace ECInput {
struct KeyEvent {
    unsigned int word; unsigned int state; unsigned int timestamp; unsigned int sequence;
};

class RawInputWin32 {
public:
    unsigned int GetModifierMask();
    void QueueEvent(KeyEvent e);
};
}

namespace Eclipse {
class PlatformWin32 {
public:
    void QueueKeyEvent(unsigned int vk, int lParam, bool isPress);
};
}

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
    ((ECInput::RawInputWin32*)((Input::DeviceStates*)Input::DeviceStates::Get())->GetRawInputDevice())
        ->QueueEvent(ev);
}
