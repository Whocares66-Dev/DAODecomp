extern "C" void __cdecl _invalid_parameter_noinfo();

struct EquipmentSet {
    int pad[8];
};

namespace ECBase {
template<class T> class ECDynArray {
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
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& ElementAt(unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    void* operator[](unsigned int index);
    T* first;
    T* last;
    static T s_default;
};
}

// FUNCTION: 0x007974D0
void* ECBase::ECDynArray<EquipmentSet>::operator[](unsigned int index)
{
    if (index < size()) {
        return &ElementAt(index);
    }
    return &s_default;
}
