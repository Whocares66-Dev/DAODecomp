// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAsBroadcaster.h"

// FUNCTION: 0x009A4840
GASAsBroadcasterCtorFunction::GASAsBroadcasterCtorFunction(GASStringContext *context) : GASCFunctionObject(Initialize)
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

// FUNCTION: 0x009A4CD0
GASObject *GASAsBroadcasterCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    return new GASAsBroadcaster(penv);
}
