// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxButton.h"
#include "gfx/GASButtonCtorFunction.h"

extern const GASNameFunction g_gasButtonFunctionTable[];

// FUNCTION: 0x009722C0
GASButtonProto::GASButtonProto(GASStringContext *context, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASButtonObject>(context, prototype, constructor)
{
    InitFunctionMembers(context, g_gasButtonFunctionTable, prototype);
    SetMemberRaw(context, context->GetBuiltin(GASBuiltin_useHandCursor), GASValue(true),
                 GASPropFlags::PropFlag_DontDelete | GASPropFlags::PropFlag_DontEnum);
}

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

// FUNCTION: 0x009BA9C0 GASPrototype<GASButtonObject>::AddInterface

const GASNameFunction g_gasButtonFunctionTable[] = {{"getDepth", &GFxASCharacter::CharacterGetDepth}, {0, 0}};

// Shared ICF stub (0x005BDCF0).
void GASButtonProto::GlobalCtor(const GASFnCall &)
{
}

// FUNCTION: 0x0096EE10 GASPrototype<GASButtonObject,GASEnvironment>::SetConstructor

// FUNCTION: 0x00971EE0 GASPrototype<GASButtonObject,GASEnvironment>::GASPrototype

// FUNCTION: 0x00971FF0 GASPrototype<GASButtonObject,GASEnvironment>::GetMemberRaw
