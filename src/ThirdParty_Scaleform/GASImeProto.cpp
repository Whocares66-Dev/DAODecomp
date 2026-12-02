// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GASImeProto.h"
#include "gfx/GASImeCtorFunction.h"

template <> GASPrototype<GASIme, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *, const GASFunctionRef &);
template <>
void GASPrototype<GASIme, GASEnvironment>::InitFunctionMembers(GASStringContext *, const GASNameFunction *,
                                                               GASObject *);
extern const GASNameFunction DAT_00B54960[];

// FUNCTION: 0x009CB120
GASImeProto::GASImeProto(GASStringContext *sc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASIme, GASEnvironment>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, DAT_00B54960, prototype);
}

// FUNCTION: 0x009CB070 GASPrototype<GASIme,GASEnvironment>::~GASPrototype
template GASPrototype<GASIme, GASEnvironment>::~GASPrototype();

// FUNCTION: 0x009CB160
GASFunctionRef GASImeCtorFunction::Register(GASGlobalContext *pgc)
{
    GASStringContext sc(pgc, 8);
    GASFunctionRef ctor(*new GASImeCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASImeProto(&sc, pgc->GetPrototype(GASBuiltin_Object), ctor);
    pgc->SetPrototype(GASBuiltin_IME, proto);
    pgc->SystemPackage->SetMemberRaw(&sc, pgc->GetBuiltin(GASBuiltin_IME), GASValue(ctor));
    return ctor;
}
