#include "gfx/GFxObject.h"

// FUNCTION: 0x00980B60
GASEnvironment* GASCFunctionObject::GetEnvironment(const GASFnCall& fn, GPtr<GFxASCharacter>* ptargetCh)
{
    return fn.Env;
}
