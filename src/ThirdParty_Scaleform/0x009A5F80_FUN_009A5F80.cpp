// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxRectangle.h"
#include "gfx/GFxPoint.h"

// Reads point properties from val's object and assigns them to r's top-left corner.
// FUNCTION: 0x009A5F80
static void GFxRectangle_SetTopLeft(GASEnvironment* penv, const GASValue& val, GASRect& r)
{
    GASObject* o = val.ToObject(penv);
    if (o)
    {
        GASPoint pt;
        GFxObject_GetPointProperties(penv, o, pt);
        r.SetTopLeft(pt);
    }
}

bool GASRectangleObject::SetMember(GASEnvironment* penv, const GASString& name, const GASValue& val, const GASPropFlags& flags)
{
    if (name == "topLeft")
    {
        GASRect r;
        GetProperties(penv, r);
        GFxRectangle_SetTopLeft(penv, val, r);
        SetProperties(penv, r);
        return true;
    }
    return GASObject::SetMember(penv, name, val, flags);
}
