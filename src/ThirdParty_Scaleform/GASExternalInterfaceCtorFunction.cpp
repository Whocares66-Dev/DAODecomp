// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxExternalInterface.h"
#include "gfx/GFxSoundObject.h"

// FUNCTION: 0x009CB330 GASExternalInterfaceCtorFunction::GASExternalInterfaceCtorFunction
GASExternalInterfaceCtorFunction::GASExternalInterfaceCtorFunction(GASStringContext *sc)
    // GASExternalInterfaceProto::GlobalCtor (Result = undefined) is folded with this identical body in the exe.
    : GASCFunctionObject(GASSoundProto::GetTransform)
{
    SetConstMemberRaw(sc, "available", GASValue(GASValue::UNSET));

    for (int n = 0; StaticFunctionTable[n].Name; n++)
    {
        SetConstMemberRaw(sc, StaticFunctionTable[n].Name, GASValue(StaticFunctionTable[n].Function),
                          GASPropFlags::PropFlag_ReadOnly | GASPropFlags::PropFlag_DontDelete |
                              GASPropFlags::PropFlag_DontEnum);
    }
}

// FUNCTION: 0x009CB400 GASExternalInterfaceCtorFunction::GetMember
bool GASExternalInterfaceCtorFunction::GetMember(GASEnvironment *env, const GASString &name, GASValue *value)
{
    if (env->GetSC()->CompareConstString_CaseCheck(name, "available"))
    {
        GFxMovieRoot *root = env->GetMovieRoot();
        value->SetBool((root->pExtIntfHandler) ? true : false);
        return true;
    }
    return GASFunctionObject::GetMember(env, name, value);
}

const GASNameFunction GASExternalInterfaceCtorFunction::StaticFunctionTable[] = {
    {"addCallback", &GASExternalInterfaceCtorFunction::AddCallback},
    {"call", &GASExternalInterfaceCtorFunction::Call},
    {0, 0}};
