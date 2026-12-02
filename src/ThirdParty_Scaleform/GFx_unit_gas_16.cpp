// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxButton.h"
#include "gfx/GFxAction.h"

// FUNCTION: 0x0096FF90
GASButtonObject::GASButtonObject(GASGlobalContext *gCtxtArg, GFxASCharacter *buttonArg)
    : GASObject(), pButton(buttonArg)
{
    GASEnvironment *penv = buttonArg->GetASEnvironment();
    Set__proto__(penv->GetSC(), gCtxtArg->GetPrototype(GASBuiltin_Button));
}
