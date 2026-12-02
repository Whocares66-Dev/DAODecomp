// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxButton.h"
#include "gfx/GASButtonCtorFunction.h"

extern const GASNameFunction DAT_00B4DB6C[];
template <> GASPrototype<GASButtonObject>::GASPrototype(GASStringContext *, GASObject *, const GASFunctionRef &);
template <>
void GASPrototype<GASButtonObject>::InitFunctionMembers(GASStringContext *, const GASNameFunction *, GASObject *);

// FUNCTION: 0x009722C0
GASButtonProto::GASButtonProto(GASStringContext *context, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASButtonObject>(context, prototype, constructor)
{
    InitFunctionMembers(context, DAT_00B4DB6C, prototype);
    SetMemberRaw(context, context->GetBuiltin(GASBuiltin_useHandCursor), GASValue(true),
                 GASPropFlags::PropFlag_DontDelete | GASPropFlags::PropFlag_DontEnum);
}

// FUNCTION: 0x009BA9C0 GASPrototype<GASButtonObject>::AddInterface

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

const GASNameFunction DAT_00B4DB6C[] = {{"getDepth", &GFxASCharacter::CharacterGetDepth}, {0, 0}};
