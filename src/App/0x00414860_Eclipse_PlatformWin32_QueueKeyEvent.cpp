#include <windows.h>
// Isolate the reconstructed headers' independent container declarations.
#define vector RawInputVector
#include "ECInput/RawInputWin32.h"  // verified class header (tools/adopt.py)
#undef vector

// Use the verified interface while isolating DeviceStates' older declaration.
namespace Input { namespace DeviceStatesHeaderInterfaces = ::ECInput; }
#define ECInput DeviceStatesHeaderInterfaces
#include "Input/DeviceStates.h"  // verified class header (tools/adopt.py)
#undef ECInput

namespace ECInput {
struct KeyEvent {
    unsigned int word; unsigned int state; unsigned int timestamp; unsigned int sequence;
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
    // The four words occupy the same argument block as a by-value KeyEvent.
    typedef void (ECInput::RawInputWin32::*QueueEventBlock)(ECInput::KeyEvent);
    (((ECInput::RawInputWin32*)((Input::DeviceStates*)Input::DeviceStates::Get())->GetRawInputDevice())
        ->*reinterpret_cast<QueueEventBlock>(&ECInput::RawInputWin32::QueueEvent))(ev);
}
