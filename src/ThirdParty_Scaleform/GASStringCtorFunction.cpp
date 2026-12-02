// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxStringObject.h"

// FUNCTION: 0x009B53A0
GASStringCtorFunction::GASStringCtorFunction(GASStringContext *context) : GASCFunctionObject(GlobalCtor)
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

// FUNCTION: 0x009B5700
GASObject *GASStringCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    GASStringObject *pobj = new GASStringObject(penv);
    pobj->SetMemberRaw(penv->GetSC(), penv->GetBuiltin(GASBuiltin_length), GASValue(GASValue::UNSET));
    return pobj;
}
