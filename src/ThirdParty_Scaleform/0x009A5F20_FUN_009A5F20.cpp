// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GRefCount.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxNumber.h"
#include "gfx/GUTF8Util.h"
#include "gfx/GFxPoint.h"
#include "gfx/GFxRectangle.h"

// Reads x, y, width, and height properties from a GASObject into a 4-element GASValue array.
// FUNCTION: 0x009A5F20
static void GFxObject_GetRectangleProperties(GASEnvironment *penv, GASObject *pobj, GASValue params[GFxRectangle_NumProperties])
{
    GASStringContext* psc = penv->GetSC();
    pobj->GetConstMemberRaw(psc, "x", &params[GFxRectangle_X]);
    pobj->GetConstMemberRaw(psc, "y", &params[GFxRectangle_Y]);
    pobj->GetConstMemberRaw(psc, "width", &params[GFxRectangle_Width]);
    pobj->GetConstMemberRaw(psc, "height", &params[GFxRectangle_Height]);
}

void Emit_GFxObject_GetRectangleProperties(GASEnvironment *penv, GASObject *pobj, GASValue params[GFxRectangle_NumProperties])
{
    GFxObject_GetRectangleProperties(penv, pobj, params);
}
