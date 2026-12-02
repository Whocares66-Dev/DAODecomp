// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxMouse.h"
#include "gfx/GFxSoundObject.h"

template <> GASPrototype<GASMouse>::GASPrototype(GASStringContext *, GASObject *, const GASFunctionRef &);
template <> void GASPrototype<GASMouse>::InitFunctionMembers(GASStringContext *, const GASNameFunction *, GASObject *);
extern const GASNameFunction DAT_00B52F74[];

// The linker folded this with the identical GASSelectionProto::GlobalCtor (0x009BE430); the exe keeps one copy.
void GASMouseProto::GlobalCtor(const GASFnCall &fn)
{
    fn.Result->SetNull();
}

// FUNCTION: 0x009C0A50
GASMouseProto::GASMouseProto(GASStringContext *sc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASMouse>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, DAT_00B52F74, prototype);
}

// FUNCTION: 0x009C0940 GASPrototype<GASMouse,GASEnvironment>::~GASPrototype
template GASPrototype<GASMouse, GASEnvironment>::~GASPrototype();

// FUNCTION: 0x009C0A90
GASFunctionRef GASMouseCtorFunction::Register(GASGlobalContext *pgc)
{
    GASStringContext sc(pgc, 8);
    GASFunctionRef ctor(*new GASMouseCtorFunction(&sc, pgc->GetMovieRoot()));
    GPtr<GASObject> proto = *new GASMouseProto(&sc, pgc->GetPrototype(GASBuiltin_Object), ctor);
    pgc->SetPrototype(GASBuiltin_Mouse, proto);
    pgc->pGlobal->SetMemberRaw(&sc, pgc->GetBuiltin(GASBuiltin_Mouse), GASValue(ctor));
    return ctor;
}

const GASNameFunction DAT_00B52F74[] = {{"addListener", &GASSoundProto::GetTransform},
                                        {"removeListener", &GASSoundProto::GetTransform},
                                        {"show", &GASSoundProto::GetTransform},
                                        {"hide", &GASSoundProto::GetTransform},
                                        {0, 0}};
