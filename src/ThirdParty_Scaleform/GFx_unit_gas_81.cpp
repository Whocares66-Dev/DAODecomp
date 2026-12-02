// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GASTransformCtorFunction.h"

// FUNCTION: 0x009C49B0
GASFunctionRef GASTransformCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASTransformCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASTransformProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_Transform, proto);
    gc->FlashGeomPackage->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_Transform), GASValue(ctor));
    return ctor;
}
