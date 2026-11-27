// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCharacter.h"

#pragma inline_depth(0)
bool EmitSetScriptMemberRaw(GFxASCharacter& character, GASStringContext* context, const GASString& name, const GASValue& value, const GASPropFlags& flags)
{
    return character.GFxASCharacter::SetMemberRaw(context, name, value, flags);
}

bool EmitGetScriptMemberRaw(GFxASCharacter& character, GASStringContext* context, const GASString& name, GASValue* value)
{
    return character.GFxASCharacter::GetMemberRaw(context, name, value);
}
#pragma inline_depth()

// FUNCTION: 0x0091FD40
void GFxASCharacter::DoDisplayCallback()
{
    if (pDisplayCallback)
        pDisplayCallback(DisplayCallbackUserPtr);
}

// FUNCTION: 0x0091FD60 GFxASCharacter::SetMemberRaw

// FUNCTION: 0x0091FD90 GFxASCharacter::GetMemberRaw

// FUNCTION: 0x0091FDD0
bool GFxASCharacter::vfA0()
{
    return unk8E;
}

// FUNCTION: 0x0097BD60
bool GFxASCharacter::InstanceOf(GASEnvironment* penv, const GASObject* prototype, bool inclInterfaces) const
{
    GASObject* object = GetASObject();
    if (object) {
        GPtr<GASObject> keepAlive(object);
        return object->InstanceOf(penv, prototype, inclInterfaces);
    }
    return false;
}
