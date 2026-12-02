// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxLoadVars.h"
#include "gfx/GFxAsBroadcaster.h"

// FUNCTION: 0x008CFFF0 GASLoadVarsObject::GetObjectType
#pragma inline_depth(0)
GASObjectInterface::ObjectType EmitGASLoadVarsObjectGetObjectType(const GASLoadVarsObject *object)
{
    return object->GASLoadVarsObject::GetObjectType();
}
#pragma inline_depth()

// FUNCTION: 0x009BC210
bool GASLoadVarsObject::SetMember(GASEnvironment *env, const GASString &name, const GASValue &value,
                                  const GASPropFlags &)
{
    GASObject::SetMemberFlags(env->GetSC(), name, 0);
    return GASObject::SetMember(env, name, value, GASPropFlags(0));
}

// FUNCTION: 0x009BCB80
void GASLoadVarsObject::NotifyOnData(GASEnvironment *penv, GASString &source)
{
    penv->Push(source);
    GASAsBroadcaster::BroadcastMessage(penv, this, penv->CreateConstString("onData"), 1, penv->GetTopIndex());
    penv->Drop1();
}

// FUNCTION: 0x009BCD60
GASLoadVarsObject::GASLoadVarsObject(GASEnvironment *penv)
{
    GASStringContext *psc = penv->GetSC();
    Set__proto__(psc, penv->GetPrototype(GASBuiltin_LoadVars));
    GASAsBroadcaster::Initialize(psc, this);
    CommonInit();
    // The object listens to itself so that its own onData/onLoad handlers receive the broadcasts.
    GASAsBroadcaster::AddListener(penv, this, this);
    GASObject::SetMemberRaw(psc, penv->CreateConstString("contentType"),
                            penv->CreateConstString("application/x-www-form-urlencoded"),
                            GASPropFlags::PropFlag_DontEnum);
    GASObject::SetMemberRaw(psc, penv->CreateConstString("loaded"), GASValue(), GASPropFlags::PropFlag_DontEnum);
}

// The same code as GASStyleSheetObject::NotifyOnLoad (0x009ADF20); the
// linker keeps one copy.
void GASLoadVarsObject::NotifyOnLoad(GASEnvironment *penv, bool success)
{
    penv->Push(success);
    GASAsBroadcaster::BroadcastMessage(penv, this, penv->CreateConstString("onLoad"), 1, penv->GetTopIndex());
    penv->Drop1();
}
