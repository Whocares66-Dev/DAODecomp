// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCapabilities.h"
#include "gfx/GFxObjectProto.h"
#include "gfx/GFxAction.h"

// FUNCTION: 0x009CA9B0
GASFunctionRef GASCapabilitiesCtorFunction::Register(GASGlobalContext *pgc)
{
    GASStringContext sc(pgc, 8);
    GASFunctionRef ctor(*new GASCapabilitiesCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASObjectProto(&sc, pgc->GetPrototype(GASBuiltin_Object), ctor);
    pgc->SetPrototype(GASBuiltin_Capabilities, proto);
    pgc->SystemPackage->SetMemberRaw(&sc, pgc->GetBuiltin(GASBuiltin_Capabilities), GASValue(ctor));
    return ctor;
}
