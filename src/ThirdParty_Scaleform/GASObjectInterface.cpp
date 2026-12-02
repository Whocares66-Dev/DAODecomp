#include "GASObjectInterface.h"

struct Outer
{
    char pad[0x6c];
};

struct GASObjectInterfaceInner
{
    virtual void v0();
    virtual void v1();
    virtual int GetType();
    Outer *ToOuter();
};

// Returns the enclosing object (this - 0x6c) when GetType() is 2, else null.

void __fastcall FUN_00980BA0(char *, void *, void *, unsigned char);

struct SomeObject
{
    void FUN_00980BA0(int, int);
};

// From src/ThirdParty_Scaleform/0x009203E0_FUN_009203E0.cpp

// FUNCTION: 0x009203E0
GASValue *GASObjectInterface::FUN_009203E0(GASValue *out, GASEnvironment *env)
{
    GASValue value;
    char *name = *reinterpret_cast<char **>(env) + 0x128;
    value.type = 0;
    if (GetMemberRaw(reinterpret_cast<GASStringContext *>(env), *reinterpret_cast<const GASString *>(name), &value))
        value.FUN_00983020(out, 0);
    else
        out->FUN_00980BA0(0, 0);
    if (value.type >= 5)
        value.FUN_00983360();
    return out;
}

// Legacy interface declaration used by the older Scaleform units.
void *GASObjectInterface::vfunction15(void *param_1)
{
    ((SomeObject *)param_1)->FUN_00980BA0(0, 0);
    return param_1;
}

// From src/ThirdParty_Scaleform/0x0099B5D0_FUN_0099B5D0.cpp
// FUNCTION: 0x0099B5D0
GASObjectInterface::GASObjectInterface()
{
    unk4 = 0;
}

// From src/ThirdParty_Scaleform/0x0099B5E0_FUN_0099B5E0.cpp
// FUNCTION: 0x0099B5E0
GASObjectInterface::~GASObjectInterface()
{
    if (unk4)
        unk4->unk8->release(unk4, 0);
}

// From src/ThirdParty_Scaleform/0x0099B7D0_FUN_0099B7D0.cpp
// FUNCTION: 0x0099B7D0
GASObjectInterface *GASObjectInterface::ScalarDeletingDtor(unsigned flags)
{
    this->GASObjectInterface::~GASObjectInterface();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// From src/ThirdParty_Scaleform/0x0099ADB0_FUN_0099ADB0.cpp
// FUNCTION: 0x0099ADB0
Outer *GASObjectInterfaceInner::ToOuter()
{
    if (GetType() == 2)
        return (Outer *)((char *)this - 0x6c);
    return 0;
}
