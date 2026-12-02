// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxStage.h"
#include "gfx/GFxSoundObject.h"

template <> GASPrototype<GASStageObject>::GASPrototype(GASStringContext *, GASObject *, const GASFunctionRef &);
template <>
void GASPrototype<GASStageObject>::InitFunctionMembers(GASStringContext *, const GASNameFunction *, GASObject *);
extern const GASNameFunction DAT_00B52914[];

// Same code as GASSelectionProto::GlobalCtor; the exe keeps one copy (0x009BE430).
void GASStageProto::GlobalCtor(const GASFnCall &fn)
{
    fn.Result->SetNull();
}

// FUNCTION: 0x009BE070
GASStageProto::GASStageProto(GASStringContext *sc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASStageObject>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, DAT_00B52914, prototype);
}

// FUNCTION: 0x009BDFE0 GASPrototype<GASStageObject,GASEnvironment>::~GASPrototype
template GASPrototype<GASStageObject, GASEnvironment>::~GASPrototype();

// FUNCTION: 0x009BE0C0
GASFunctionRef GASStageCtorFunction::Register(GASGlobalContext *pgc)
{
    GASStringContext sc(pgc, 8);
    GASFunctionRef ctor(*new GASStageCtorFunction(&sc, pgc->GetMovieRoot()));
    GPtr<GASObject> proto = *new GASStageProto(&sc, pgc->GetPrototype(GASBuiltin_Object), ctor);
    pgc->SetPrototype(GASBuiltin_Stage, proto);
    pgc->pGlobal->SetMemberRaw(&sc, pgc->GetBuiltin(GASBuiltin_Stage), GASValue(ctor));
    return ctor;
}

// FUNCTION: 0x009A8280 GASPrototype<GASStageObject,GASEnvironment>::AddInterface

const GASNameFunction DAT_00B52914[] = {{"addListener", &GASSoundProto::GetTransform},
                                        {"removeListener", &GASSoundProto::GetTransform},
                                        {"broadcastMessage", &GASSoundProto::GetTransform},
                                        {0, 0}};
