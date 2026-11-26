// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GRefCount.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxNumber.h"
#include "gfx/GUTF8Util.h"
#include "gfx/GFxPoint.h"
#include "gfx/GFxRectangle.h"

// FUNCTION: 0x009A7520 GFxRectangle_GetBottomRight
static GASValue GFxRectangle_GetBottomRight(GASEnvironment* penv, GASRect r)
{
    GPtr<GASPointObject> pt = *new GASPointObject(penv);
    pt->SetProperties(penv, GASPoint(r.Right, r.Bottom));
    return GASValue(pt);
}

bool GASRectangleObject::GetMember(GASEnvironment *penv, const GASString &name, GASValue* val)
{
    GASRect r;
    GetProperties(penv, r);
    *val = GFxRectangle_GetBottomRight(penv, r);
    return true;
}
