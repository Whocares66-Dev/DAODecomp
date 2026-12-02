// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxTextFormat.h"

// FUNCTION: 0x009A3F50
GASTextFormatCtorFunction::GASTextFormatCtorFunction(GASStringContext *) : GASCFunctionObject(GlobalCtor)
{
}

// FUNCTION: 0x009A3F70
GASObject *GASTextFormatCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    return new GASTextFormatObject(penv);
}
