// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxRectangle.h"
#include "gfx/GFxPoint.h"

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

static void GFxRectangle_SetSize(GASEnvironment* penv, const GASValue& val, GASRect& r)
{
    GASObject* o = val.ToObject(penv);
    if (o)
    {
        GASPoint pt;
        GFxObject_GetPointProperties(penv, o, pt);
        r.SetSize(pt.x, pt.y);
    }
}

// FUNCTION: 0x009A77A0
bool GASRectangleObject::SetMember(GASEnvironment* penv, const GASString& name, const GASValue& val, const GASPropFlags& flags)
{
    if (flags.GetReadOnly())
        return false;

    if (name == "left")
    {
        GASRect r;
        GetProperties(penv, r);
        r.Left = val.ToNumber(penv);
        SetProperties(penv, r);
        return true;
    }
    else if (name == "top")
    {
        GASRect r;
        GetProperties(penv, r);
        r.Top = val.ToNumber(penv);
        SetProperties(penv, r);
        return true;
    }
    else if (name == "right")
    {
        GASRect r;
        GetProperties(penv, r);
        r.Right = val.ToNumber(penv);
        SetProperties(penv, r);
        return true;
    }
    else if (name == "bottom")
    {
        GASRect r;
        GetProperties(penv, r);
        r.Bottom = val.ToNumber(penv);
        SetProperties(penv, r);
        return true;
    }
    else if (name == "topLeft")
    {
        GASRect r;
        GetProperties(penv, r);
        GFxRectangle_SetTopLeft(penv, val, r);
        SetProperties(penv, r);
        return true;
    }
    else if (name == "bottomRight")
    {
        GASRect r;
        GetProperties(penv, r);
        GFxRectangle_SetBottomRight(penv, val, r);
        SetProperties(penv, r);
        return true;
    }
    else if (name == "size")
    {
        GASRect r;
        GetProperties(penv, r);
        GFxRectangle_SetSize(penv, val, r);
        SetProperties(penv, r);
        return true;
    }

    return GASObject::SetMember(penv, name, val, flags);
}
