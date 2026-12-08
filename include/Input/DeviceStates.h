#pragma once
// Input::DeviceStates, 0x2C bytes (the function-local static of Get 0x00402C30,
// 0x00C1D1C0): an ECBase::ECList of input events (+0: the VC8 list, +0xC its
// fallback Event; the base constructor ECList<ECInput::Event>(Event) is
// 0x0087DAC0, called with a default-built Event at 0x0087DD50) and the raw
// input devices (ECBase::ECDynArray<ECInput::IRawInput*> at +0x1C: 0x0087DD57
// lea ecx,[esi+0x1C]; call ECDynArray(unsigned) 0x0040D610).
#include "Input.h"
#include "ECBase/ECList.h"
#include "ECBase/ECDynArray.h"
#include "ECInput/IRawInput.h"
#include "ECInput/Event.h"
namespace ECInput
{
class RawInputWin32;
}

class Input::DeviceStates : public ECBase::ECList<ECInput::Event>
{
  public:
    DeviceStates();                          // 0x0087DD00
    ~DeviceStates();                         // 0x0087DB00
    static DeviceStates *Get();              // 0x00402C30
    ECInput::IRawInput *GetRawInputDevice(); // 0x004145A0
    // the raw input device's index, reserved once under one guard (0x00C1D270):
    // GetRawInputDevice 0x004145A0 and AddRawInputDevice 0x0087DC50 inline it
    inline unsigned &GetRawInputDevice(int)
    {
        static int s_guard = 0;
        if (!(s_guard & 1))
        {
            s_guard |= 1;
            static_cast<volatile unsigned &>(s_rawInputDeviceIndex) = s_nextDeviceIndex++;
        }
        return s_rawInputDeviceIndex;
    }
    void Poll(ECBase::ECDynArray<ECInput::Event> *events);                              // 0x0087D9E0
    void GetInputState(InputWord *word, Input::StateAnswer *out);  // 0x0087DA50
    void AddRawInputDevice();                           // 0x0087DC50
    static int s_nextDeviceIndex;                       // 0x00C1D260
    static unsigned s_rawInputDeviceIndex;              // 0x00C1D26C
    ECBase::ECDynArray<ECInput::IRawInput *> rawInputs; // +0x1C
};
