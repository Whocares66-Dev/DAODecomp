// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxStringObject.h"

// FUNCTION: 0x009B5780 GASPrototype<GASStringObject,GASEnvironment>::GASPrototype
template GASPrototype<GASStringObject, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                     const GASFunctionRef &);

// FUNCTION: 0x009B5AB0
GASFunctionRef GASStringCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASStringCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASStringProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_String, proto);
    gc->pGlobal->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_String), GASValue(ctor));
    return ctor;
}
