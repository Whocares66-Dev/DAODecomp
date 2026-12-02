// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GASMatrixCtorFunction.h"

// FUNCTION: 0x009C6570
GASFunctionRef GASMatrixCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASMatrixCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASMatrixProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_Matrix, proto);
    gc->FlashGeomPackage->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_Matrix), GASValue(ctor));
    return ctor;
}
