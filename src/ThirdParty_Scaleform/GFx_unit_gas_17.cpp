// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxButton.h"
#include "gfx/GFxAction.h"

// FUNCTION: 0x00970020
GASButtonObject::GASButtonObject(GASEnvironment *penv) : GASObject()
{
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_Button));
}
