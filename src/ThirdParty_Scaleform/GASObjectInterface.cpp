#include "../../include/GASObjectInterface.h"

void __fastcall FUN_00980BA0(char*, void*, void*, unsigned char);

struct SomeObject { void FUN_00980BA0(int, int); };

// From src/ThirdParty_Scaleform/0x009203E0_FUN_009203E0.cpp
// FUNCTION: 0x009203E0
GASValue* GASObjectInterface::FUN_009203E0(GASValue* out, GASEnvironment* env) {
    GASValue value;
    char* name = *reinterpret_cast<char**>(env) + 0x128;
    value.type = 0;
    if (vf13(env, name, &value))
        value.FUN_00983020(out, 0);
    else
        out->FUN_00980BA0(0, 0);
    if (value.type >= 5) value.FUN_00983360();
    return out;
}

// From src/ThirdParty_Scaleform/0x0099ADD0_FUN_0099ADD0.cpp
// FUNCTION: 0x0099ADD0
void* GASObjectInterface::vfunction15(void* param_1) {
    ((SomeObject*)param_1)->FUN_00980BA0(0, 0);
    return param_1;
}

// From src/ThirdParty_Scaleform/0x0099B5D0_FUN_0099B5D0.cpp
// FUNCTION: 0x0099B5D0
GASObjectInterface::GASObjectInterface() {
    unk4 = 0;
}

// From src/ThirdParty_Scaleform/0x0099B5E0_FUN_0099B5E0.cpp
// FUNCTION: 0x0099B5E0
GASObjectInterface::~GASObjectInterface() {
    if (unk4) unk4->unk8->release(unk4, 0);
}

// From src/ThirdParty_Scaleform/0x0099B7D0_FUN_0099B7D0.cpp
// FUNCTION: 0x0099B7D0
GASObjectInterface* GASObjectInterface::ScalarDeletingDtor(unsigned flags)
{
    this->GASObjectInterface::~GASObjectInterface();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

