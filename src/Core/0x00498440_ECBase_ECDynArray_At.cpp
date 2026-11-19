extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
struct Offer {
    int pad[0x5D];
};

template<class T> class ECDynArray {
public:
    void* At(unsigned int index);
    unsigned int size() const { return unk4 == 0 ? 0 : (unsigned int)(unk8 - unk4); }
    __forceinline T& ElementAt(unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(unk4 + n);
    }
    int pad0;
    T* unk4;
    T* unk8;
    static T s_default;
};
}

// FUNCTION: 0x00498440
void* ECBase::ECDynArray<ECBase::Offer>::At(unsigned int index)
{
    if (index < size()) {
        return &ElementAt(index);
    }
    return &s_default;
}
