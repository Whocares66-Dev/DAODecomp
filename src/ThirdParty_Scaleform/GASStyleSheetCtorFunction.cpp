// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GASStyleSheetCtorFunction.h"
#include "gfx/GASStyleSheetProto.h"
#include "gfx/GFxText.h"

void FUN_009AE1D0(const GASFnCall &fn);

// FUNCTION: 0x009AE540
GASStyleSheetCtorFunction::GASStyleSheetCtorFunction(GASStringContext *) : GASCFunctionObject(FUN_009AE1D0)
{
}

// FUNCTION: 0x009AE560
GASObject *GASStyleSheetCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    return new GASStyleSheetObject(penv);
}

// FUNCTION: 0x009AE590
GASFunctionRef GASStyleSheetCtorFunction::Register(GASGlobalContext *pgc)
{
    GASStringContext sc(pgc, 8);
    GASFunctionRef ctor(*new GASStyleSheetCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASStyleSheetProto(&sc, pgc->GetPrototype(GASBuiltin_Object), ctor);
    pgc->SetPrototype(GASBuiltin_StyleSheet, proto);
    GASFunctionRef textFieldCtor =
        static_cast<GASTextFieldProto *>(pgc->GetPrototype(GASBuiltin_TextField).GetPtr())->GetConstructor();
    textFieldCtor->SetMemberRaw(&sc, pgc->GetBuiltin(GASBuiltin_StyleSheet), GASValue(ctor));
    return ctor;
}
