// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GASColorTransformCtorFunction.h"

// FUNCTION: 0x009C95B0
GASFunctionRef GASColorTransformCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASColorTransformCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASColorTransformProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_ColorTransform, proto);
    gc->FlashGeomPackage->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_ColorTransform), GASValue(ctor));
    return ctor;
}
