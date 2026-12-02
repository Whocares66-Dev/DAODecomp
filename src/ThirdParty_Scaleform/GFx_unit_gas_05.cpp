// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GASTextFieldCtorFunction.h"

// FUNCTION: 0x00929F30
GASFunctionRef GASTextFieldCtorFunction::Register(GASGlobalContext *pgc)
{
    GASStringContext sc(pgc, 8);
    GASFunctionRef ctor(*new GASTextFieldCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASTextFieldProto(&sc, pgc->GetPrototype(GASBuiltin_Object), ctor);
    pgc->SetPrototype(GASBuiltin_TextField, proto);
    pgc->pGlobal->SetMemberRaw(&sc, pgc->GetBuiltin(GASBuiltin_TextField), GASValue(ctor));
    pgc->FUN_00928B10(&sc, ctor.GetObjectPtr());
    return ctor;
}

// FUNCTION: 0x00929B40
GASObject *GASTextFieldCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    return new GASTextFieldObject(penv);
}
