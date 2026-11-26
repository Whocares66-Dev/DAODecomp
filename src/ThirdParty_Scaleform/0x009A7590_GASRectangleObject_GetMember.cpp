// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GTypes2DF.h"
#include "gfx/GFxRectangle.h"
#include "gfx/GFxPoint.h"

static GASValue GFxRectangle_GetTopLeft(GASEnvironment* penv, GASRect r)
{
    GPtr<GASPointObject> pt = *new GASPointObject(penv);
    pt->SetProperties(penv, r.TopLeft());
    return GASValue(pt.GetPtr());
}

static GASValue GFxRectangle_GetBottomRight(GASEnvironment* penv, GASRect r)
{
    GPtr<GASPointObject> pt = *new GASPointObject(penv);
    pt->SetProperties(penv, r.BottomRight());
    return GASValue(pt.GetPtr());
}

static GASValue GFxRectangle_GetSize(GASEnvironment* penv, GASRect r)
{
    GPtr<GASPointObject> pt = *new GASPointObject(penv);
    pt->SetProperties(penv, GASPoint(r.Width(), r.Height()));
    return GASValue(pt.GetPtr());
}

// FUNCTION: 0x009A7590
bool GASRectangleObject::GetMember(GASEnvironment* penv, const GASString& name, GASValue* val)
{
    if (name == "left")
    {
        GASRect r;
        GetProperties(penv, r);
        *val = GASValue(r.Left);
        return true;
    }
    else if (name == "right")
    {
        GASRect r;
        GetProperties(penv, r);
        *val = GASValue(r.Right);
        return true;
    }
    else if (name == "top")
    {
        GASRect r;
        GetProperties(penv, r);
        *val = GASValue(r.Top);
        return true;
    }
    else if (name == "bottom")
    {
        GASRect r;
        GetProperties(penv, r);
        *val = GASValue(r.Bottom);
        return true;
    }
    else if (name == "topLeft")
    {
        GASRect r;
        GetProperties(penv, r);
        *val = GFxRectangle_GetTopLeft(penv, r);
        return true;
    }
    else if (name == "bottomRight")
    {
        GASRect r;
        GetProperties(penv, r);
        *val = GFxRectangle_GetBottomRight(penv, r);
        return true;
    }
    else if (name == "size")
    {
        GASRect r;
        GetProperties(penv, r);
        *val = GFxRectangle_GetSize(penv, r);
        return true;
    }

    return GASObject::GetMember(penv, name, val);
}
