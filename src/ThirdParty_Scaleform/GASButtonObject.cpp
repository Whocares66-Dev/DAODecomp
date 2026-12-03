// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxButton.h"
#include "gfx/GFxAction.h"
#include "gfx/GASButtonCtorFunction.h"

#pragma inline_depth(0)
GASObjectInterface::ObjectType EmitGASButtonObject_GetObjectType(const GASButtonObject *object)
{
    return object->GASButtonObject::GetObjectType();
}
#pragma inline_depth()

// FUNCTION: 0x0096FF80 GASButtonObject::GetObjectType

// FUNCTION: 0x0096FF90
GASButtonObject::GASButtonObject(GASGlobalContext *gCtxtArg, GFxASCharacter *buttonArg)
    : GASObject(), pButton(buttonArg)
{
    GASEnvironment *penv = buttonArg->GetASEnvironment();
    Set__proto__(penv->GetSC(), gCtxtArg->GetPrototype(GASBuiltin_Button));
}

// FUNCTION: 0x00970020
GASButtonObject::GASButtonObject(GASEnvironment *penv) : GASObject()
{
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_Button));
}

// FUNCTION: 0x00970090
GASObject *GASButtonCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    return new GASButtonObject(penv);
}
