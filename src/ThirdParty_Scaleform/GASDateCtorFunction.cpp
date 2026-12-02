// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxDate.h"

// FUNCTION: 0x009C35C0
GASDateCtorFunction::GASDateCtorFunction(GASStringContext *context) : GASCFunctionObject(GlobalCtor)
{
    GASStringContext *__restrict saved = context;
    GASObjectInterface *__restrict object = this;
    for (int i = 0; StaticFunctionTable[i].Name; ++i)
    {
        const GASPropFlags flags(GASPropFlags::PropFlag_ReadOnly | GASPropFlags::PropFlag_DontDelete |
                                 GASPropFlags::PropFlag_DontEnum);
        object->SetConstMemberRaw(saved, StaticFunctionTable[i].Name, GASValue(StaticFunctionTable[i].Function), flags);
    }
}

// FUNCTION: 0x009C3670 GASDateCtorFunction::CreateNewObject
GASObject *GASDateCtorFunction::CreateNewObject(GASEnvironment *env) const
{
    return new GASDate(env);
}

// FUNCTION: 0x009C36A0 GASDateCtorFunction::Register
GASFunctionRef GASDateCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASDateCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASDateProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_Date, proto);
    gc->pGlobal->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_Date), GASValue(ctor));
    return ctor;
}

const GASNameFunction GASDateCtorFunction::StaticFunctionTable[] = {{"UTC", &GASDateCtorFunction::DateUTC}, {0, 0}};
