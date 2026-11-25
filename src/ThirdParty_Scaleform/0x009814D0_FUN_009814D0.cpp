// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"

// FUNCTION: 0x009814D0
void GASEnvironment::CallPush(const GASFunctionObject* funcObjArg)
{
    CallStack.Push(GPtr<GASFunctionObject>(const_cast<GASFunctionObject*>(funcObjArg)));
}
