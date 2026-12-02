// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GASStyleSheetCtorFunction.h"
#include "gfx/GASStyleSheetProto.h"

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
