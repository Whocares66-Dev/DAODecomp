// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxDate.h"

// FUNCTION: 0x009826E0 GASPrototype<GASObject,GASEnvironment>::GASPrototype
template GASPrototype<GASObject, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *, const GASFunctionRef &);

// FUNCTION: 0x009C36A0
GASFunctionRef GASDateCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASDateCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASDateProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_Date, proto);
    gc->pGlobal->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_Date), GASValue(ctor));
    return ctor;
}
