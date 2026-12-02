// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAsBroadcaster.h"

// FUNCTION: 0x009A4D40
GASFunctionRef GASAsBroadcasterCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASAsBroadcasterCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASAsBroadcasterProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_AsBroadcaster, proto);
    gc->pGlobal->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_AsBroadcaster), GASValue(ctor));
    return ctor;
}
