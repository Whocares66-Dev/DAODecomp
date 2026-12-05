// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"

// Emits GASFunctionObject::GetObjectType (returns Object_Function = 0x17,
// GASObjectInterface slot 2).
#pragma inline_depth(0)
GASObjectInterface::ObjectType ForceEmit_GASFunctionObject_GetObjectType(const GASFunctionObject *obj)
{
    return obj->GASFunctionObject::GetObjectType();
}
#pragma inline_depth()

// FUNCTION: 0x009206A0 GASFunctionObject::GetObjectType

// FUNCTION: 0x00980D20 GASObjectInterface::Set_constructor

// Gives the function the prototype's __proto__ and, when the prototype has
// one, its constructor.
// FUNCTION: 0x00980D80
void GASFunctionObject::SetProtoAndCtor(GASStringContext *psc, GASObject *pprototype)
{
    Set__proto__(psc, pprototype);
    GASFunctionRef ctor = pprototype->Get_constructor(psc);
    if (!ctor.IsNull())
        Set_constructor(psc, ctor);
}

// From src/ThirdParty_Scaleform/0x00980DE0_FUN_00980DE0.cpp
// FUNCTION: 0x00980DE0
GASFunctionRef GASFunctionObject::ToFunction()
{
    return GASFunctionRef(this);
}

// From src/ThirdParty_Scaleform/0x009817E0_FUN_009817E0.cpp
// FUNCTION: 0x009817E0
GASFunctionObject::GASFunctionObject(GASStringContext *psc) : GASObject((GASStringContext *)0)
{
}

// FUNCTION: 0x00981810
GASFunctionObject::~GASFunctionObject()
{
}
