#include "../../include/GFxLineStyle.h"

namespace GMemory {
void __stdcall Free(void* ptr);
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Physics {
class JointPrototype : public Graphics::IMemoryFootprint {
public:
    JointPrototype();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~JointPrototype();
    JointPrototype* ScalarDeletingDtor(unsigned flags);
};
}

// From src/ThirdParty_Scaleform/0x009CEBD0_FUN_009CEBD0.cpp
// FUNCTION: 0x009CEBD0
GFxLineStyle::GFxLineStyle()
{
    unk14 = 1.0f;
    unk4 = 0;
    data = 0;
    unk10 = 0;
}

// From src/ThirdParty_Scaleform/0x009CEF70_FUN_009CEF70.cpp
// FUNCTION: 0x009CEF70
GFxLineStyle::~GFxLineStyle() {
    GFxLineStyleData* ptr = data;
    if (ptr != 0) {
        ptr->FUN_009CEB60();
        GMemory::Free(ptr);
    }
}

// From src/ThirdParty_Scaleform/0x009CEFC0_FUN_009CEFC0.cpp
// FUNCTION: 0x009CEFC0
void GFxLineStyle::FUN_009CEFC0(int* target) {
    typedef void (__thiscall *Method)(int*, Value);
    (*(Method**)(target))[0x50 / 4](target, unk8);
}

// From src/ThirdParty_Scaleform/0x009CFA00_FUN_009CFA00.cpp
// FUNCTION: 0x009CFA00
GFxLineStyle* GFxLineStyle::ScalarDeletingDtor(unsigned flags)
{
    this->GFxLineStyle::~GFxLineStyle();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// From src/ThirdParty_Scaleform/0x009D0170_FUN_009D0170.cpp
// FUNCTION: 0x009D0170
GFxLineStyle::GFxLineStyle(int value) {
    data = 0;
    FUN_009CFA20(value);
}


