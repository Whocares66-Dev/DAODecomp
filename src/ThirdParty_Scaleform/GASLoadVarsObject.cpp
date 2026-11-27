// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxLoadVars.h"

// FUNCTION: 0x008CFFF0 GASLoadVarsObject::GetObjectType
#pragma inline_depth(0)
GASObjectInterface::ObjectType EmitGASLoadVarsObjectGetObjectType(const GASLoadVarsObject* object)
{
    return object->GASLoadVarsObject::GetObjectType();
}
#pragma inline_depth()


// FUNCTION: 0x009BC210
bool GASLoadVarsObject::SetMember(GASEnvironment* env, const GASString& name, const GASValue& value, const GASPropFlags&)
{
    GASObject::SetMemberFlags(env->GetSC(), name, 0);
    return GASObject::SetMember(env, name, value, GASPropFlags(0));
}
