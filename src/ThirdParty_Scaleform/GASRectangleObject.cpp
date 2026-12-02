// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GTypes2DF.h"
#include "gfx/GFxRectangle.h"
#include "gfx/GFxPoint.h"
#include "gfx/GFxValue.h"
#include "gfx/GFxAction.h"

// FUNCTION: 0x009A5F20
static void GFxObject_GetRectangleProperties(GASEnvironment *penv, GASObject *pobj,
                                             GASValue params[GFxRectangle_NumProperties])
{
    GASStringContext *psc = penv->GetSC();
    pobj->GetConstMemberRaw(psc, "x", &params[GFxRectangle_X]);
    pobj->GetConstMemberRaw(psc, "y", &params[GFxRectangle_Y]);
    pobj->GetConstMemberRaw(psc, "width", &params[GFxRectangle_Width]);
    pobj->GetConstMemberRaw(psc, "height", &params[GFxRectangle_Height]);
}

void EmitRectanglePropertyReader(GASEnvironment *env, GASObject *object,
                                 GASValue properties[GFxRectangle_NumProperties])
{
    GFxObject_GetRectangleProperties(env, object, properties);
}

// FUNCTION: 0x009A5F80
static void GFxRectangle_SetTopLeft(GASEnvironment *penv, const GASValue &val, GASRect &r)
{
    GASObject *o = val.ToObject(penv);
    if (o)
    {
        GASPoint pt;
        GFxObject_GetPointProperties(penv, o, pt);
        r.SetTopLeft(pt);
    }
}

// FUNCTION: 0x009A5FB0
static void GFxRectangle_SetBottomRight(GASEnvironment *penv, const GASValue &val, GASRect &r)
{
    GASObject *o = val.ToObject(penv);
    if (o)
    {
        GASPoint pt;
        GFxObject_GetPointProperties(penv, o, pt);
        r.SetBottomRight(pt);
    }
}

// FUNCTION: 0x009A5FE0
void GASRectangleObject::GetProperties(GASStringContext *psc, GASValue params[GFxRectangle_NumProperties])
{
    GASObjectInterface::GetConstMemberRaw(psc, "x", &params[GFxRectangle_X]);
    GASObjectInterface::GetConstMemberRaw(psc, "y", &params[GFxRectangle_Y]);
    GASObjectInterface::GetConstMemberRaw(psc, "width", &params[GFxRectangle_Width]);
    GASObjectInterface::GetConstMemberRaw(psc, "height", &params[GFxRectangle_Height]);
}

// FUNCTION: 0x009A6040
void GASRectangleObject::SetProperties(GASStringContext *context, const GASValue values[GFxRectangle_NumProperties])
{
    GASObjectInterface::SetConstMemberRaw(context, "x", values[GFxRectangle_X]);
    GASObjectInterface::SetConstMemberRaw(context, "y", values[GFxRectangle_Y]);
    GASObjectInterface::SetConstMemberRaw(context, "width", values[GFxRectangle_Width]);
    GASObjectInterface::SetConstMemberRaw(context, "height", values[GFxRectangle_Height]);
}

// FUNCTION: 0x009A60A0
void GASRectangleObject::SetProperties(GASEnvironment *penv, const GASRect &rect)
{
    GASStringContext *psc = penv->GetSC();
    SetConstMemberRaw(psc, "x", GASValue(rect.Left));
    SetConstMemberRaw(psc, "y", GASValue(rect.Top));
    SetConstMemberRaw(psc, "width", GASValue(rect.Width()));
    SetConstMemberRaw(psc, "height", GASValue(rect.Height()));
}

// FUNCTION: 0x009A67B0 GFxRectangle_GetSize
static GASValue GFxRectangle_GetSize(GASEnvironment *penv, GASRect r)
{
    GPtr<GASPointObject> pt = *new GASPointObject(penv);
    pt->SetProperties(penv, GASPoint(r.Width(), r.Height()));
    return GASValue(pt);
}

// FUNCTION: 0x009A6820
static void GFxRectangle_SetSize(GASEnvironment *penv, const GASValue &val, GASRect &r)
{
    GASObject *o = val.ToObject(penv);
    if (o)
    {
        GASPoint pt;
        GFxObject_GetPointProperties(penv, o, pt);
        r.SetSize(pt.x, pt.y);
    }
}

// FUNCTION: 0x009A6860
void GASRectangleObject::GetProperties(GASEnvironment *penv, GASRect &rect)
{
    GASValue values[GFxRectangle_NumProperties];
    GASStringContext *psc = penv->GetSC();
    GetConstMemberRaw(psc, "x", &values[GFxRectangle_X]);
    GetConstMemberRaw(psc, "y", &values[GFxRectangle_Y]);
    GetConstMemberRaw(psc, "width", &values[GFxRectangle_Width]);
    GetConstMemberRaw(psc, "height", &values[GFxRectangle_Height]);

    volatile GASNumber width = values[GFxRectangle_Width].ToNumber(penv);
    GASNumber height = values[GFxRectangle_Height].ToNumber(penv);
    GASNumber x = values[GFxRectangle_X].ToNumber(penv);
    GASNumber y = values[GFxRectangle_Y].ToNumber(penv);
    rect.Left = x;
    rect.Top = y;
    rect.Right = width + x;
    rect.Bottom = y + height;
}

// FUNCTION: 0x009A74B0
static GASValue GFxRectangle_GetTopLeft(GASEnvironment *penv, GASRect r)
{
    GPtr<GASPointObject> pt = *new GASPointObject(penv);
    pt->SetProperties(penv, r.TopLeft());
    return GASValue(pt.GetPtr());
}

// FUNCTION: 0x009A7520
static GASValue GFxRectangle_GetBottomRight(GASEnvironment *penv, GASRect r)
{
    GPtr<GASPointObject> pt = *new GASPointObject(penv);
    pt->SetProperties(penv, r.BottomRight());
    return GASValue(pt.GetPtr());
}

// From src/ThirdParty_Scaleform/0x009A7590_GASRectangleObject_GetMember.cpp
// FUNCTION: 0x009A7590
bool GASRectangleObject::GetMember(GASEnvironment *penv, const GASString &name, GASValue *val)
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

// From src/ThirdParty_Scaleform/0x009A77A0_GASRectangleObject_SetMember.cpp
// FUNCTION: 0x009A77A0
bool GASRectangleObject::SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val,
                                   const GASPropFlags &flags)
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

// Emits GASRectangleObject::GetObjectType (returns Object_Rectangle = 0x11,
// GASObjectInterface slot 2).
#pragma inline_depth(0)
GASObjectInterface::ObjectType ForceEmit_GASRectangleObject_GetObjectType(const GASRectangleObject *obj)
{
    return obj->GASRectangleObject::GetObjectType();
}
#pragma inline_depth()

// FUNCTION: 0x009A79F0 GASRectangleObject::GetObjectType
