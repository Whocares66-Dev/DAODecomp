// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GRefCount.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxNumber.h"
#include "gfx/GUTF8Util.h"
#include "gfx/GFxPoint.h"
#include "gfx/GFxRectangle.h"

// Converts a GASValue to a point object and sets the rectangle's right/bottom from its size.
// FUNCTION: 0x009A6820
static void FUN_009A6820(GASEnvironment* penv, const GASValue& val, GASRect& r)
{
    GASObject* o = val.ToObject(penv);
    if (o)
    {
        GASPoint pt;
        GFxObject_GetPointProperties(penv, o, pt);
        r.SetSize(pt.x, pt.y);
    }
}

void Keep_Caller(GASEnvironment* penv, const GASValue& val, GASRect& r)
{
    FUN_009A6820(penv, val, r);
}
