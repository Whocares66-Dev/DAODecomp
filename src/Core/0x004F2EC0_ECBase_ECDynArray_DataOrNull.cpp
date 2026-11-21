#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
void __cdecl _invalid_parameter_noinfo();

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
    void* DataOrNull();
    T* first;
    T* last;
};
}

// FUNCTION: 0x004F2EC0
void* ECBase::ECDynArray<Math::VectorUA4f>::DataOrNull()
{
    int count = 0;
    Math::VectorUA4f* f = first;
    if (f != 0) {
        count = last - f;
    }
    if (f != 0 && count != 0) {
        if (f > last) {
            _invalid_parameter_noinfo();
        }
        if (f >= last) {
            _invalid_parameter_noinfo();
        }
        return f;
    }
    return 0;
}
