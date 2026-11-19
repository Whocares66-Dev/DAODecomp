namespace GUI {
namespace GUIPaperdoll {
struct CharData;
}
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    void* At(unsigned int index);
    unsigned int size() const { return unk4 == 0 ? 0 : (unsigned int)(unk8 - unk4); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(unk4 + n);
    }
    int pad0;
    T* unk4;
    T* unk8;
    static T* s_default;
};

template<class T> T* ECDynArray<T>::s_default = 0;
}

// FUNCTION: 0x007B2830
template<class T> void* ECBase::ECDynArray<T>::At(unsigned int index) {
    if (index < size()) {
        return &(*this)[index];
    }
    return &s_default;
}

template void* ECBase::ECDynArray<GUI::GUIPaperdoll::CharData*>::At(unsigned int);
