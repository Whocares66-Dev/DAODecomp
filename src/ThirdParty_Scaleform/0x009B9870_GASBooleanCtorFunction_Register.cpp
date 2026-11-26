// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
#include "gfx/GFxBoolean.h"

// FUNCTION: 0x009B9870
GASFunctionRef GASBooleanCtorFunction::Register(GASGlobalContext* gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASBooleanCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASBooleanProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_Boolean, proto);
    gc->pGlobal->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_Boolean), GASValue(ctor));
    return ctor;
}
