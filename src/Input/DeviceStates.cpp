// Both reconstructed headers declare their own vector template. DeviceStates
// uses the version with checked indexing and positional insertion.
#include <windows.h>
#define vector RawInputVector
#include "ECInput/RawInputWin32.h"
#undef vector

// Isolate the old interface declaration while keeping the verified interface
// as the type used by DeviceStates and its rawInputs member.
namespace Input { namespace DeviceStatesHeaderInterfaces = ::ECInput; }
#define ECInput DeviceStatesHeaderInterfaces
#include "../../include/Input/DeviceStates.h"
#undef ECInput

extern "C" void __cdecl _invalid_parameter_noinfo();

struct Elem16;

__forceinline void Add(std::vector<ECInput::IRawInput*>& v, ECInput::RawInputWin32* p, unsigned i) { v.insert(&p, i); }

namespace Stub {
struct Zero {
    int v[4];
    Quad* ZeroDwords_0_4_8_C();
};
}

namespace Input {
struct StateGuard {
    StateGuard(int) {}
    void _Free() throw();
    ~StateGuard() { _Free(); }
};
}

__forceinline int Input::DeviceStates::InitHelper(DeviceStates* self)
{
    Stub::Zero buf;
    Quad* z = buf.ZeroDwords_0_4_8_C();
    Quad q = *z;
    self->InitEvents(q);
    return 0;
}

// From src/Input/0x00402C30_Input_DeviceStates_Get.cpp
// FUNCTION: 0x00402C30
void* Input::DeviceStates::Get()
{
    static Input::DeviceStates s_instance;
    return &s_instance;
}

// From src/Input/0x004145A0_Input_DeviceStates_GetRawInputDevice.cpp
// FUNCTION: 0x004145A0 Input::DeviceStates::GetRawInputDevice
ECInput::IRawInput* Input::DeviceStates::GetRawInputDevice()
{
    static int s_guard;
    if (!(s_guard & 1)) {
        s_guard |= 1;
        static_cast<volatile unsigned&>(s_rawInputDeviceIndex) = s_nextDeviceIndex++;
    }
    unsigned index;
    memcpy(&index, &s_rawInputDeviceIndex, sizeof(index));
    return rawInputs[index];
}

// From src/Input/0x0087D9E0_Input_DeviceStates_Poll.cpp
// FUNCTION: 0x0087D9E0
void Input::DeviceStates::Poll(void* sink)
{
    for (unsigned i = 0; i < rawInputs.size(); ++i)
        rawInputs[i]->Poll(sink);
}

// From src/Input/0x0087DA50_Input_DeviceStates_GetInputState.cpp
// FUNCTION: 0x0087DA50
void Input::DeviceStates::GetInputState(unsigned int* word, void* out) {
 for (unsigned i=0; i < rawInputs.size(); ++i) rawInputs[i]->GetInputState(word, out);
}

// From src/Input/0x0087DAC0_Input_DeviceStates_InitEvents.cpp
// FUNCTION: 0x0087DAC0
void* Input::DeviceStates::InitEvents(Quad v) {
    unk4 = std::list<Elem16>::_Buyheadnode();
    q = v;
    unk8 = 0;
    return this;
}

// From src/Input/0x0087DB00_Input_DeviceStates_DeviceStates.cpp
// FUNCTION: 0x0087DB00
Input::DeviceStates::~DeviceStates()
{
    unsigned i = 0;
    while (i < rawInputs.size()) {
        ECInput::IRawInput* p = rawInputs[i];
        if (p)
            delete p;
        rawInputs[i] = 0;
        ++i;
    }
}

// From src/Input/0x0087DC50_Input_DeviceStates_AddRawInputDevice.cpp
// FUNCTION: 0x0087DC50
void Input::DeviceStates::AddRawInputDevice()
{
    unsigned int index = GetRawInputDevice(0);
    Add(rawInputs, new ECInput::RawInputWin32(), index);
}

// From src/Input/0x0087DD00_Input_DeviceStates_DeviceStates.cpp
// FUNCTION: 0x0087DD00
Input::DeviceStates::DeviceStates() : list(InitHelper(this)), rawInputs(0)
{
    AddRawInputDevice();
}



