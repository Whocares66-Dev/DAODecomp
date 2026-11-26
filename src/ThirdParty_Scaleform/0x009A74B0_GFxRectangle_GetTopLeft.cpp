// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GRefCount.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxNumber.h"
#include "gfx/GUTF8Util.h"
#include "gfx/GFxPoint.h"
#include "gfx/GFxRectangle.h"

// FUNCTION: 0x009A74B0 GFxRectangle_GetTopLeft
static GASValue GFxRectangle_GetTopLeft(GASEnvironment* penv, GASRect r)
{
    GPtr<GASPointObject> pt = *new GASPointObject(penv);
    pt->SetProperties(penv, GASPoint(r.Left, r.Top));
    return GASValue(pt);
}

bool GASRectangleObject::GetMember(GASEnvironment *penv, const GASString &name, GASValue* val)
{
    GASRect r;
    GetProperties(penv, r);
    *val = GFxRectangle_GetTopLeft(penv, r);
    return true;
}
