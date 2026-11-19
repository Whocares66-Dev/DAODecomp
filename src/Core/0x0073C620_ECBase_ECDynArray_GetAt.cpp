class CGameEffect;

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    void* At(unsigned int index);
    int pad0;
    int unk4;
    int unk8;
};

template<> class ECDynArray<CGameEffect*> {
public:
    void* At(unsigned int index);
    unsigned int size() const { return unk4 == 0 ? 0 : (unsigned int)(unk8 - unk4); }
    CGameEffect*& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(unk4 + n);
    }
    static ECDynArray s_default;
    int pad0;
    CGameEffect** unk4;
    CGameEffect** unk8;
};
}

// FUNCTION: 0x0073C620
void* ECBase::ECDynArray<CGameEffect*>::At(unsigned int index) {
    if (index < size())
        return &(*this)[index];
    return &s_default;
}
