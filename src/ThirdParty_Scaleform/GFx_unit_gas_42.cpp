// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GASRectangleCtorFunction.h"
#include "gfx/GFxRectangle.h"

// FUNCTION: 0x009A8930
GASFunctionRef GASRectangleCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASRectangleCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASRectangleProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_Rectangle, proto);
    gc->FlashGeomPackage->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_Rectangle), GASValue(ctor));
    return ctor;
}
