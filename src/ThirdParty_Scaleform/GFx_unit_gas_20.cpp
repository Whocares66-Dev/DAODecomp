// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GASButtonCtorFunction.h"

// FUNCTION: 0x00972340
GASFunctionRef GASButtonCtorFunction::Register(GASGlobalContext *pgc)
{
    GASStringContext sc(pgc, 8);
    GASFunctionRef ctor(*new GASButtonCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASButtonProto(&sc, pgc->GetPrototype(GASBuiltin_Object), ctor);
    pgc->SetPrototype(GASBuiltin_Button, proto);
    pgc->pGlobal->SetMemberRaw(&sc, pgc->GetBuiltin(GASBuiltin_Button), GASValue(ctor));
    return ctor;
}
