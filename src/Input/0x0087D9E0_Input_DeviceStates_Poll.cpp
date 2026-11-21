extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECInput {
class IRawInput {
public:
    virtual void vf00();
    virtual void Poll(void* sink);
};
}

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;

    __forceinline unsigned size() const {
        if (!first) return 0;
        return last - first;
    }
    __forceinline T& vec_at(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned i) {
        if (first == 0 || !(i < size())) return s_default;
        return vec_at(i);
    }
};
}

namespace Input {
class DeviceStates {
public:
    int pad0[7];
    std::vector<ECInput::IRawInput*> rawInputs;
    void Poll(void* sink);
};
}

// FUNCTION: 0x0087D9E0
void Input::DeviceStates::Poll(void* sink)
{
    for (unsigned i = 0; i < rawInputs.size(); ++i)
        rawInputs[i]->Poll(sink);
}
