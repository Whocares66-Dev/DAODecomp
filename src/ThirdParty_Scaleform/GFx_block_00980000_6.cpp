// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"

// From src/ThirdParty_Scaleform/0x00980DE0_FUN_00980DE0.cpp
// FUNCTION: 0x00980DE0
GASFunctionRef GASFunctionObject::ToFunction()
{
    return GASFunctionRef(this);
}

// From src/ThirdParty_Scaleform/0x00981490_FUN_00981490.cpp
// FUNCTION: 0x00981490
void GASEnvironment::AddFrameBarrier()
{
    LocalFrames.push_back(0);
}

// From src/ThirdParty_Scaleform/0x009814D0_FUN_009814D0.cpp
// FUNCTION: 0x009814D0
void GASEnvironment::CallPush(const GASFunctionObject* funcObjArg)
{
    CallStack.Push(GPtr<GASFunctionObject>(const_cast<GASFunctionObject*>(funcObjArg)));
}
