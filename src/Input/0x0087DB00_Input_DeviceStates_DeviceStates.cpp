extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECInput {
class IRawInput {
public:
    virtual void vf00(int flags);
};
}

namespace std {
template<class T> class list {
public:
    int pad0[7];
    ~list() throw();
};

template<class T> class vector {
public:
    static T s_default;
    int proxy;
    T* first;
    T* last;
    T* end;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& vec_at(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    T& operator[](unsigned i) {
        if (first == 0 || !(i < size()))
            return s_default;
        return vec_at(i);
    }
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Input {
class DeviceStates : public std::list<int> {
public:
    std::vector<ECInput::IRawInput*> rawInputs;
    ~DeviceStates();
};
}

// FUNCTION: 0x0087DB00
Input::DeviceStates::~DeviceStates()
{
    unsigned i = 0;
    while (i < rawInputs.size()) {
        ECInput::IRawInput* p = rawInputs[i];
        if (p)
            p->vf00(1);
        rawInputs[i] = 0;
        ++i;
    }
}
