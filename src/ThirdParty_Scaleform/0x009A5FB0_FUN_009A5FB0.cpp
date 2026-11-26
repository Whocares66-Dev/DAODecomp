// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxRectangle.h"
#include "gfx/GFxPoint.h"

// Reads point properties from val's object and assigns them to r's bottom-right corner.
// FUNCTION: 0x009A5FB0
static void GFxRectangle_SetBottomRight(GASEnvironment* penv, const GASValue& val, GASRect& r)
{
    GASObject* o = val.ToObject(penv);
    if (o)
    {
        GASPoint pt;
        GFxObject_GetPointProperties(penv, o, pt);
        r.SetBottomRight(pt);
    }
}

bool GASRectangleObject::SetMember(GASEnvironment* penv, const GASString& name, const GASValue& val, const GASPropFlags& flags)
{
    if (name == "bottomRight")
    {
        GASRect r;
        GetProperties(penv, r);
        GFxRectangle_SetBottomRight(penv, val, r);
        SetProperties(penv, r);
        return true;
    }
    return GASObject::SetMember(penv, name, val, flags);
}
