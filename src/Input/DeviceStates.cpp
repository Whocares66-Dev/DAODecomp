// Input::DeviceStates' source file: the event list and the raw input devices
// (DeviceStates.h).
#include "PCH/CorePCH.h"
#include <limits>
#include <string.h>
#include "MapWithDescriptor.h"
#include "LocString.h"
#include "Input/DeviceStates.h"
#include "ECInput/RawInputWin32.h"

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
template <> ECBase::ECList<ECInput::Event>::ECList(ECInput::Event fallback) : defaultValue(fallback)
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
template <>
void ECBase::ECDynArray<ECInput::IRawInput *>::InsertAt(ECInput::IRawInput *const &value, unsigned int index)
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

#pragma bss_seg(push, ".bss$inf1")
static float DAT_00c3b430 = std::numeric_limits<float>::infinity();
#pragma bss_seg(pop)

#pragma bss_seg(push, ".bss$inf2")
static double DAT_00c3b348 = std::numeric_limits<double>::infinity();
#pragma bss_seg(pop)

// FUNCTION: 0x00AD3DB0 `dynamic initializer for 'DAT_00c3b430''
// FUNCTION: 0x00AD3DC0 `dynamic initializer for 'DAT_00c3b348''
// FUNCTION: 0x00AD3DD0 `dynamic initializer for 'DAT_00c3b350''
// FUNCTION: 0x00AD8D30 `dynamic atexit destructor for 'DAT_00c3b350''
MapWithDescriptor DAT_00c3b350((LocString()));
// FUNCTION: 0x00AD3E00 `dynamic initializer for 'DAT_00c3b3c0''
// FUNCTION: 0x00AD8D40 `dynamic atexit destructor for 'DAT_00c3b3c0''
MapWithDescriptor DAT_00c3b3c0((LocString()));
// FUNCTION: 0x00AD3E30 `dynamic initializer for 'DAT_00c3b3f8''
// FUNCTION: 0x00AD8D50 `dynamic atexit destructor for 'DAT_00c3b3f8''
MapWithDescriptor DAT_00c3b3f8((LocString()));
// FUNCTION: 0x00AD3E60 `dynamic initializer for 'DAT_00c3b388''
// FUNCTION: 0x00AD8D60 `dynamic atexit destructor for 'DAT_00c3b388''
MapWithDescriptor DAT_00c3b388((LocString()));
