#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"

// FUNCTION: 0x00981890
GASCFunctionObject::GASCFunctionObject(GASStringContext* psc, GASObject* pprototype, GASCFunctionPtr func) throw()
    : GASFunctionObject(0), pFunction(func)
{
    GASObject::Set__proto__(psc, 0);
}
