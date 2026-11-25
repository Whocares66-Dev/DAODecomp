#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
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
    bool operator==(void* other);
    bool operator!=(void* other);
};
}

// FUNCTION: 0x004ABFD0
bool ECBase::ECDynArray<ECBase::ECString>::operator!=(void* other)
{
    return !operator==(other);
}
