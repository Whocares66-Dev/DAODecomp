#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Math {

}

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
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    void* At(unsigned int index);
    static T s_default;
    T* first;
    T* last;
};
}

// FUNCTION: 0x004F28A0
void* ECBase::ECDynArray<Math::VectorUA4f>::At(unsigned int index)
{
    if (index < size()) {
        return &(*this)[index];
    }
    return &s_default;
}
