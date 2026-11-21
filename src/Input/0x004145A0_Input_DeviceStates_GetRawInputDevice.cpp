#include <string.h>
extern "C" void __cdecl _invalid_parameter_noinfo();

// Retrieves the raw input interface using its lazily assigned device index.
namespace ECInput {
class IRawInput;
}

namespace std {
template<class T>
struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;

    __forceinline unsigned size() const
    {
        return first == 0 ? 0 : (unsigned)(last - first);
    }

    __forceinline T& vec_at(unsigned i)
    {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }

    __forceinline T& operator[](unsigned i)
    {
        if (first == 0 || !(i < size()))
            return s_default;
        return vec_at(i);
    }
};
}

namespace Input {
class DeviceStates {
public:
    ECInput::IRawInput* GetRawInputDevice();
    static int s_nextDeviceIndex;
    static unsigned s_rawInputDeviceIndex;
    int pad0[7];
    std::vector<ECInput::IRawInput*> rawInputs;
};
}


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
