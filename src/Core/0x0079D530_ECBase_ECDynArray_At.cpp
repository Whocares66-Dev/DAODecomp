class CCVisualEffect;

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class A, class B>
struct pair {
    A first;
    B second;
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void* At(unsigned int index);
    int pad0;
    T* unk4;
    T* unk8;
    unsigned int size() const { return unk4 == 0 ? 0 : (unsigned int)(unk8 - unk4); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(unk4 + n);
    }
    static T s_default;
};
}

// FUNCTION: 0x0079D530
void* ECBase::ECDynArray<std::pair<unsigned int, CCVisualEffect*> >::At(unsigned int index)
{
    if (index < size()) {
        return &(*this)[index];
    }
    return &s_default;
}
