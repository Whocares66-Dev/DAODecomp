// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxArray.h"

// FUNCTION: 0x009B8570
GASArrayObject::GASArrayObject(GASEnvironment *penv) : LogPtr(penv->GetLog())
{
    RecursionCount = 0;
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_Array));
}

// FUNCTION: 0x009B8600
GASArrayObject::GASArrayObject(GASStringContext *psc) : LogPtr(0)
{
    RecursionCount = 0;
    Set__proto__(psc, psc->pContext->GetPrototype(GASBuiltin_Array));
}

// FUNCTION: 0x009B8670
GASArrayObject::GASArrayObject(GASStringContext *psc, GASObject *pprototype) : LogPtr(0)
{
    RecursionCount = 0;
    Set__proto__(psc, pprototype);
}

// FUNCTION: 0x009B86C0
GASArrayObject::~GASArrayObject()
{
    Resize(0);
}
