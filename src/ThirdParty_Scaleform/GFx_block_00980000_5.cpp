#include "gfx/GFxObject.h"
#include "gfx/GFxAction.h"

struct Object;
struct ObjectMethods { void (__fastcall *addref)(Object*); void (__fastcall *release)(Object*, int); };
struct Object { int unk0, unk4; ObjectMethods* unk8; };
struct FUN_00980C80_owner {
    Object* unk0;
    Object* unk4;
    unsigned char unk8;
    void FUN_00980C80(Object*, bool);
    void FUN_00980E50(const FUN_00980C80_owner& other);
};
// Copies the object references and ownership flag from another wrapper.

// From src/ThirdParty_Scaleform/0x00980E50_FUN_00980E50.cpp
// FUNCTION: 0x00980E50
void FUN_00980C80_owner::FUN_00980E50(const FUN_00980C80_owner& other) {
    if (this != &other) {
        Object* old = unk0;
        if (!(unk8 & 2) && old && old != other.unk0)
            old->unk8->release(old, 0);
        unk0 = other.unk0;
        if (!(unk8 & 2) && unk0 && old != other.unk0)
            unk0->unk8->addref(unk0);
        if (other.unk4)
            FUN_00980C80(other.unk4, (other.unk8 & 1) != 0);
        else
            FUN_00980C80(0, false);
    }
}

// From src/ThirdParty_Scaleform/0x00981860_FUN_00981860.cpp
// FUNCTION: 0x00981860
GASCFunctionObject::GASCFunctionObject(GASStringContext* psc) : GASFunctionObject(0), pFunction(0) {}

// From src/ThirdParty_Scaleform/0x00981890_FUN_00981890.cpp
// FUNCTION: 0x00981890
GASCFunctionObject::GASCFunctionObject(GASStringContext* psc, GASObject* pprototype, GASCFunctionPtr func) throw()
    : GASFunctionObject(0), pFunction(func)
{
    GASObject::Set__proto__(psc, 0);
}

// From src/ThirdParty_Scaleform/0x00981920_FUN_00981920.cpp
// FUNCTION: 0x00981920
GASCFunctionObject::GASCFunctionObject(GASCFunctionPtr func) : GASFunctionObject(0), pFunction(func) {}
