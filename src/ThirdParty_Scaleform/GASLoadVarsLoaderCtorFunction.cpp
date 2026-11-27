// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GASLoadVarsLoaderCtorFunction.h"

void FUN_009BC410(const GASFnCall &fn);

// FUNCTION: 0x009BC8C0
GASLoadVarsLoaderCtorFunction::GASLoadVarsLoaderCtorFunction(GASStringContext *)
    : GASCFunctionObject(FUN_009BC410) {}
