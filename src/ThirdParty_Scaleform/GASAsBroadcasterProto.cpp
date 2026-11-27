// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAsBroadcaster.h"

// FUNCTION: 0x009A47F0
void GASAsBroadcasterProto::RemoveListener(const GASFnCall& fn)
{
    if (fn.NArgs >= 1)
        fn.Result->SetBool(GASAsBroadcaster::RemoveListener(fn.Env, fn.ThisPtr, fn.Arg(0).ToObjectInterface(fn.Env)));
}
