// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GASStyleSheetCtorFunction.h"

void FUN_009AE1D0(const GASFnCall &fn);

// FUNCTION: 0x009AE540
GASStyleSheetCtorFunction::GASStyleSheetCtorFunction(GASStringContext *)
    : GASCFunctionObject(FUN_009AE1D0) {}
