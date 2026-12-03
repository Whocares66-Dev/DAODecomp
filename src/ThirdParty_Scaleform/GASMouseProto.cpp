// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxMouse.h"
#include "gfx/GFxSoundObject.h"

extern const GASNameFunction g_gasMouseFunctionTable[];

// The linker folded this with the identical GASSelectionProto::GlobalCtor (0x009BE430); the exe keeps one copy.
void GASMouseProto::GlobalCtor(const GASFnCall &fn)
{
    fn.Result->SetNull();
}

// FUNCTION: 0x009C0A50
GASMouseProto::GASMouseProto(GASStringContext *sc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASMouse>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, g_gasMouseFunctionTable, prototype);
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

const GASNameFunction g_gasMouseFunctionTable[] = {{"addListener", &GASSoundProto::GetTransform},
                                                   {"removeListener", &GASSoundProto::GetTransform},
                                                   {"show", &GASSoundProto::GetTransform},
                                                   {"hide", &GASSoundProto::GetTransform},
                                                   {0, 0}};
