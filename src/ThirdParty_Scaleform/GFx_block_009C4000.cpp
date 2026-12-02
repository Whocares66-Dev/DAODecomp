// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxMatrix.h"
#include "gfx/GFxPoint.h"

// Fills marr with the members a, b, c, d, tx and ty; one the object lacks gets its identity-matrix value.
// FUNCTION: 0x009C4B20
GASMatrixObject::GASMatrixArray *GASMatrixObject::GetMatrixAsValuesArray(GASStringContext *psc, GASMatrixArray *marr)
{
    GASValue *v = *marr;
    if (!GetConstMemberRaw(psc, "a", v + 0))
        v[0] = 1;
    if (!GetConstMemberRaw(psc, "b", v + 1))
        v[1] = 0;
    if (!GetConstMemberRaw(psc, "c", v + 2))
        v[2] = 0;
    if (!GetConstMemberRaw(psc, "d", v + 3))
        v[3] = 1;
    if (!GetConstMemberRaw(psc, "tx", v + 4))
        v[4] = 0;
    if (!GetConstMemberRaw(psc, "ty", v + 5))
        v[5] = 0;
    return marr;
}

// Copies an object's x and y members into params.
// FUNCTION: 0x009C66E0
void GFxObject_GetPointProperties(GASEnvironment *penv, GASObject *pobj, GASValue params[GFxPoint_NumProperties])
{
    GASStringContext *sc = penv->GetSC();
    pobj->GetMemberRaw(sc, sc->GetBuiltin(GASBuiltin_x), params + GFxPoint_X);
    pobj->GetMemberRaw(sc, sc->GetBuiltin(GASBuiltin_y), params + GFxPoint_Y);
}
