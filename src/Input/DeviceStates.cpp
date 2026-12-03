// Input::DeviceStates' source file: the event list and the raw input devices
// (DeviceStates.h).
#include <string.h>
#include "Input/DeviceStates.h"
#include "ECInput/RawInputWin32.h"

// From src/Input/0x004145A0_Input_DeviceStates_GetRawInputDevice.cpp
// FUNCTION: 0x004145A0 Input::DeviceStates::GetRawInputDevice
ECInput::IRawInput *Input::DeviceStates::GetRawInputDevice()
{
    static int s_guard;
    if (!(s_guard & 1))
    {
        s_guard |= 1;
        static_cast<volatile unsigned &>(s_rawInputDeviceIndex) = s_nextDeviceIndex++;
    }
    unsigned index;
    memcpy(&index, &s_rawInputDeviceIndex, sizeof(index));
    return rawInputs[index];
}

// From src/Input/0x0087D9E0_Input_DeviceStates_Poll.cpp
// FUNCTION: 0x0087D9E0
void Input::DeviceStates::Poll(void *sink)
{
    for (unsigned i = 0; i < rawInputs.size(); ++i)
        rawInputs[i]->Poll(sink);
}

// From src/Input/0x0087DA50_Input_DeviceStates_GetInputState.cpp
// FUNCTION: 0x0087DA50
void Input::DeviceStates::GetInputState(unsigned int *word, void *out)
{
    for (unsigned i = 0; i < rawInputs.size(); ++i)
        rawInputs[i]->GetInputState(word, out);
}

// FUNCTION: 0x0087DAC0
// ECList's constructor for the event list (DeviceStates' base): the head node,
// the fallback event, the size
template <> ECBase::ECList<ECInput::Event>::ECList(ECInput::Event fallback) : unkC(fallback)
{
}

// From src/Input/0x0087DB00_Input_DeviceStates_DeviceStates.cpp
// FUNCTION: 0x0087DB00
Input::DeviceStates::~DeviceStates()
{
    unsigned i = 0;
    while (i < rawInputs.size())
    {
        ECInput::IRawInput *p = rawInputs[i];
        if (p)
            delete p;
        rawInputs[i] = 0;
        ++i;
    }
}

// FUNCTION: 0x0087DBD0
template <> void ECBase::ECDynArray<ECInput::IRawInput *>::InsertAt(ECInput::IRawInput *const &value, unsigned int index)
{
    if (this->RawFirst() && index < this->size())
    {
        this->insert(this->begin() + index, value);
    }
    else
    {
        this->push_back(value);
    }
}

// the device passed by value into an inline helper: the new expression's result
// and the value InsertAt takes by address share one stack slot (0x0087DC50; a
// named local or a converted temporary gets a second slot)
static __forceinline void InsertDevice(ECBase::ECDynArray<ECInput::IRawInput *> &devices, ECInput::IRawInput *device,
                                       unsigned int index)
{
    devices.InsertAt(device, index);
}

// From src/Input/0x0087DC50_Input_DeviceStates_AddRawInputDevice.cpp
// FUNCTION: 0x0087DC50
void Input::DeviceStates::AddRawInputDevice()
{
    unsigned int index = GetRawInputDevice(0);
    InsertDevice(rawInputs, new ECInput::RawInputWin32(), index);
}

// From src/Input/0x0087DD00_Input_DeviceStates_DeviceStates.cpp
// FUNCTION: 0x0087DD00
Input::DeviceStates::DeviceStates() : ECBase::ECList<ECInput::Event>(ECInput::Event()), rawInputs(0)
{
    AddRawInputDevice();
}

int Input::DeviceStates::s_nextDeviceIndex;
unsigned Input::DeviceStates::s_rawInputDeviceIndex;
