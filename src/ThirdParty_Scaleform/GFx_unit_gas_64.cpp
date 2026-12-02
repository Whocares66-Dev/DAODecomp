// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GASColorCtorFunction.h"
#include "gfx/GFxColor.h"

// FUNCTION: 0x009BABA0
GASFunctionRef GASColorCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASColorCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASColorProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_Color, proto);
    gc->pGlobal->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_Color), GASValue(ctor));
    return ctor;
}
