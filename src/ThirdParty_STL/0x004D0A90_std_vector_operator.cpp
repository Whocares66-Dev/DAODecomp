struct Resource {
    int data[16];
};

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    __forceinline T& ElementAt(unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(_Myfirst + n);
    }
    void* operator[](unsigned int index);
    T* _Myfirst;
    T* _Mylast;
    static T s_default;
};
}

// FUNCTION: 0x004D0A90
void* std::vector<Resource>::operator[](unsigned int index)
{
    if (index < size()) {
        return &ElementAt(index);
    }
    return &s_default;
}
