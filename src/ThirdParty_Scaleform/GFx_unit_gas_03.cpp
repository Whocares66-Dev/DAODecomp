// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxText.h"
#include "gfx/GFxAction.h"

// FUNCTION: 0x00929900
GASTextFieldObject::GASTextFieldObject(GASGlobalContext *gCtxt, GFxASCharacter *ptextfield)
    : GASObject(), pTextField(ptextfield)
{
    GASEnvironment *penv = ptextfield->GetASEnvironment();
    Set__proto__(penv->GetSC(), gCtxt->GetPrototype(GASBuiltin_TextField));
    pIMECompositionStringStyles = 0;
}
