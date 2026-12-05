// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
#include "gfx/GFxSprite.h"

// FUNCTION: 0x009203E0 GASObjectInterface::Get__constructor__

// FUNCTION: 0x0099B5E0
GASObjectInterface::~GASObjectInterface()
{
}

// FUNCTION: 0x0099B7D0 GASObjectInterface::`scalar deleting destructor'

// FUNCTION: 0x0099AD70
GFxASCharacter *GASObjectInterface::ToASCharacter()
{
    if (IsASCharacter())
        return static_cast<GFxASCharacter *>(this);
    return 0;
}

// FUNCTION: 0x0099AD90
GASObject *GASObjectInterface::ToASObject()
{
    if (IsASObject())
        return static_cast<GASObject *>(this);
    return 0;
}

// FUNCTION: 0x0099ADB0
GFxSprite *GASObjectInterface::ToSprite()
{
    if (IsSprite())
        return static_cast<GFxSprite *>(this);
    return 0;
}

// FUNCTION: 0x0099B600
GASObject *GASObjectInterface::FindOwner(GASStringContext *psc, const GASString &name)
{
    for (GASObjectInterface *pobj = this; pobj; pobj = pobj->Get__proto__())
    {
        if (pobj->HasMember(psc, name, false))
            return static_cast<GASObject *>(pobj);
    }
    return 0;
}

// FUNCTION: 0x009317B0
void GASObjectInterface::Set__constructor__(GASStringContext *context, const GASFunctionRef &constructor)
{
    SetMemberRaw(context, context->GetBuiltin(GASBuiltin___constructor__), GASValue(constructor),
                 GASPropFlags::PropFlag_DontEnum | GASPropFlags::PropFlag_DontDelete);
}

// FUNCTION: 0x00931810
GASFunctionRef GASObjectInterface::Get_constructor(GASStringContext *context)
{
    GASValue value;
    if (GetMemberRaw(context, context->GetBuiltin(GASBuiltin_constructor), &value))
        return value.ToFunction(0);
    return 0;
}
