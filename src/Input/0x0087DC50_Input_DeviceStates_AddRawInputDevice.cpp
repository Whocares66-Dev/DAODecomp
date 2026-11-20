// Candidate for 0x0087DC50 Input::DeviceStates::AddRawInputDevice.

namespace ECInput {
class IRawInput;
class RawInputWin32 {
public:
    RawInputWin32();
    virtual ~RawInputWin32() {}
    int pad[99];
};
}

namespace std {
template<class T> class vector {
public:
    void insert(void* value, unsigned int index);
};
}

namespace Input {
class DeviceStates {
public:
    static void* Get();
    __forceinline unsigned GetRawInputDevice() { static int s_guard = 0; if (!(s_guard & 1)) { s_guard |= 1; s_rawInputDeviceIndex = s_nextDeviceIndex++; } return s_rawInputDeviceIndex; }
    void AddRawInputDevice();
    static int s_nextDeviceIndex;
    static int s_rawInputDeviceIndex;
    static int s_guard;
    int pad0[7];
    std::vector<ECInput::IRawInput*> rawInputs;
};
}

__forceinline void Add(std::vector<ECInput::IRawInput*>& v, ECInput::RawInputWin32* p, unsigned i) { v.insert(&p, i); }

// FUNCTION: 0x0087DC50
void Input::DeviceStates::AddRawInputDevice()
{
    unsigned int index = GetRawInputDevice();
    Add(rawInputs, new ECInput::RawInputWin32(), index);
}







