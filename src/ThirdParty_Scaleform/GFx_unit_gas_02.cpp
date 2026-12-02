// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxText.h"
#include "gfx/GFxAction.h"

// FUNCTION: 0x00929890
GASTextFieldObject::GASTextFieldObject(GASEnvironment *penv) : GASObject()
{
    pIMECompositionStringStyles = 0;
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_TextField));
}
