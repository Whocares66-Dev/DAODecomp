// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxSelection.h"
#include "gfx/GFxSoundObject.h"

template <> GASPrototype<GASSelection>::GASPrototype(GASStringContext *, GASObject *, const GASFunctionRef &);
template <>
void GASPrototype<GASSelection>::InitFunctionMembers(GASStringContext *, const GASNameFunction *, GASObject *);
extern const GASNameFunction DAT_00B52C20[];

// FUNCTION: 0x009BF310
GASSelectionProto::GASSelectionProto(GASStringContext *sc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASSelection>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, DAT_00B52C20, prototype);
}

// FUNCTION: 0x009BF280 GASPrototype<GASSelection,GASEnvironment>::~GASPrototype
template GASPrototype<GASSelection, GASEnvironment>::~GASPrototype();

// FUNCTION: 0x009BF360
GASFunctionRef GASSelectionCtorFunction::Register(GASGlobalContext *pgc)
{
    GASStringContext sc(pgc, 8);
    GASFunctionRef ctor(*new GASSelectionCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASSelectionProto(&sc, pgc->GetPrototype(GASBuiltin_Object), ctor);
    pgc->SetPrototype(GASBuiltin_Selection, proto);
    pgc->pGlobal->SetMemberRaw(&sc, pgc->GetBuiltin(GASBuiltin_Selection), GASValue(ctor));
    return ctor;
}

const GASNameFunction DAT_00B52C20[] = {
    {"addListener", &GASSoundProto::GetTransform},    {"broadcastMessage", &GASSoundProto::GetTransform},
    {"getBeginIndex", &GASSoundProto::GetTransform},  {"getCaretIndex", &GASSoundProto::GetTransform},
    {"getEndIndex", &GASSoundProto::GetTransform},    {"getFocus", &GASSoundProto::GetTransform},
    {"setFocus", &GASSoundProto::GetTransform},       {"setSelection", &GASSoundProto::GetTransform},
    {"removeListener", &GASSoundProto::GetTransform}, {0, 0}};
