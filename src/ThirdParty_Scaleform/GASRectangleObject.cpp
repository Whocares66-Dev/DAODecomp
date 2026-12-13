// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GTypes2DF.h"
#include "gfx/GFxRectangle.h"
#include "gfx/GFxPoint.h"
#include "gfx/GFxValue.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxString.h"
#include "gfx/GASRectangleCtorFunction.h"

// The properties a new rectangle gets: x, y, width and height undefined (NaN) or zero.
// FUNCTION: 0x00AD4590 `dynamic initializer for 'GFxRectangle_DefaultParams''
// FUNCTION: 0x00AD9150 `dynamic atexit destructor for 'GFxRectangle_DefaultParams''
extern const GASValue GFxRectangle_DefaultParams[GFxRectangle_NumProperties] = {GASValue(0), GASValue(0), GASValue(0),
                                                                                GASValue(0)};

// FUNCTION: 0x00AD45A0 `dynamic initializer for 'GFxRectangle_NanParams''
// FUNCTION: 0x00AD9180 `dynamic atexit destructor for 'GFxRectangle_NanParams''
extern const GASValue GFxRectangle_NanParams[GFxRectangle_NumProperties] = {
    GASValue(GASNumberUtil::NaN()), GASValue(GASNumberUtil::NaN()), GASValue(GASNumberUtil::NaN()),
    GASValue(GASNumberUtil::NaN())};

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

// FUNCTION: 0x009A6180
void GASRectangleProto::Offset(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Rectangle, "Rectangle");
    GASValue x, y;
    if (fn.NArgs > 0)
    {
        x = fn.Arg(0);
        if (fn.NArgs > 1)
            y = fn.Arg(1);
    }
    GASRectangleObject *self = static_cast<GASRectangleObject *>(fn.ThisPtr);
    GASValue values[GFxRectangle_NumProperties];
    self->GetProperties(fn.Env->GetSC(), values);
    values[GFxRectangle_X] = GASValue(x.ToNumber(fn.Env) + values[GFxRectangle_X].ToNumber(fn.Env));
    values[GFxRectangle_Y] = GASValue(y.ToNumber(fn.Env) + values[GFxRectangle_Y].ToNumber(fn.Env));
    self->SetProperties(fn.Env->GetSC(), values);
}

// FUNCTION: 0x009A6310
void GASRectangleProto::OffsetPoint(const GASFnCall &fn)
{
    if (fn.NArgs > 0)
    {
        CHECK_THIS_PTR(fn, Rectangle, "Rectangle");
        GASRectangleObject *self = static_cast<GASRectangleObject *>(fn.ThisPtr);
        GASObject *object = fn.Arg(0).ToObject(fn.Env);
        GASValue values[GFxRectangle_NumProperties];
        if (!object)
        {
            self->GetProperties(fn.Env->GetSC(), values);
            values[GFxRectangle_X] = GASValue(GASNumberUtil::NaN());
            values[GFxRectangle_Y] = GASValue(GASNumberUtil::NaN());
            self->SetProperties(fn.Env->GetSC(), values);
            return;
        }

        GASValue point[GFxPoint_NumProperties];
        GFxObject_GetPointProperties(fn.Env, object, point);
        if (object->GetObjectType() != Object_Point &&
            (point[GFxPoint_X].IsUndefined() || point[GFxPoint_Y].IsUndefined()))
        {
            self->GetProperties(fn.Env->GetSC(), values);
            values[GFxRectangle_X] = GASValue(GASNumberUtil::NaN());
            values[GFxRectangle_Y] = GASValue(GASNumberUtil::NaN());
            self->SetProperties(fn.Env->GetSC(), values);
            return;
        }
        self->GetProperties(fn.Env->GetSC(), values);
        values[GFxRectangle_X] = GASValue(point[GFxPoint_X].ToNumber(fn.Env) + values[GFxRectangle_X].ToNumber(fn.Env));
        values[GFxRectangle_Y] = GASValue(point[GFxPoint_Y].ToNumber(fn.Env) + values[GFxRectangle_Y].ToNumber(fn.Env));
        self->SetProperties(fn.Env->GetSC(), values);
    }
}

// FUNCTION: 0x009A65D0
void GASRectangleProto::ToString(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Rectangle, "Rectangle");
    GASRectangleObject *self = static_cast<GASRectangleObject *>(fn.ThisPtr);
    if (self)
    {
        GASValue values[GFxRectangle_NumProperties];
        self->GetProperties(fn.Env->GetSC(), values);

        GASString strings[GFxRectangle_NumProperties] = {
            values[GFxRectangle_X].ToString(fn.Env, 6), values[GFxRectangle_Y].ToString(fn.Env, 6),
            values[GFxRectangle_Width].ToString(fn.Env, 6), values[GFxRectangle_Height].ToString(fn.Env, 6)};
        GFxString text;
        text += "(x=";
        text += strings[GFxRectangle_X].ToCStr();
        text += ", y=";
        text += strings[GFxRectangle_Y].ToCStr();
        text += ", width=";
        text += strings[GFxRectangle_Width].ToCStr();
        text += ", height=";
        text += strings[GFxRectangle_Height].ToCStr();
        text += ")";
        fn.Result->SetString(fn.Env->CreateString(text));
    }
}

// FUNCTION: 0x009A67B0 GFxRectangle_GetSize
static GASValue GFxRectangle_GetSize(GASEnvironment *penv, GASRect r)
{
    GPtr<GASPointObject> pt(new GASPointObject(penv), GPtr<GASPointObject>::Adopt);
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

// FUNCTION: 0x009A6950
void GASRectangleProto::Contains(const GASFnCall &fn)
{
    if (fn.NArgs > 1)
    {
        GASValue x(fn.Arg(0));
        GASValue y(fn.Arg(1));
        CHECK_THIS_PTR(fn, Rectangle, "Rectangle");
        GASRectangleObject *self = static_cast<GASRectangleObject *>(fn.ThisPtr);
        GASRect rect;
        self->GetProperties(fn.Env, rect);
        GASNumber px = x.ToNumber(fn.Env);
        GASNumber py = y.ToNumber(fn.Env);
        if (px == rect.Right)
            px += 1.0;
        if (py == rect.Bottom)
            py += 1.0;
        fn.Result->SetBool(rect.Contains(px, py));
    }
    else
    {
        fn.Result->SetBool(false);
    }
}

// FUNCTION: 0x009A6AC0
void GASRectangleProto::ContainsPoint(const GASFnCall &fn)
{
    if (fn.NArgs > 0)
    {
        GASObject *o = fn.Arg(0).ToObject(fn.Env);
        if (o)
        {
            CHECK_THIS_PTR(fn, Rectangle, "Rectangle");
            GASRectangleObject *pthis = static_cast<GASRectangleObject *>(fn.ThisPtr);
            GASSERT(pthis);
            GASValue params[GFxPoint_NumProperties];
            GASRect r1;
            pthis->GetProperties(fn.Env, r1);
            GFxObject_GetPointProperties(fn.Env, o, params);
            if ((o->GetObjectType() != Object_Point) &&
                (params[GFxPoint_X].IsUndefined() || params[GFxPoint_Y].IsUndefined()))
            {
                return;
            }
            GASPoint pt;
            static_cast<GASPointObject *>(o)->GetProperties(fn.Env, pt);
            if (pt.x == r1.Right)
                pt.x += 1.0;
            if (pt.y == r1.Bottom)
                pt.y += 1.0;
            fn.Result->SetBool(r1.Contains(pt));
        }
    }
}

// FUNCTION: 0x009A6C40
void GASRectangleProto::ContainsRectangle(const GASFnCall &fn)
{
    if (fn.NArgs > 0)
    {
        GASObject *o = fn.Arg(0).ToObject(fn.Env);
        if (o)
        {
            CHECK_THIS_PTR(fn, Rectangle, "Rectangle");
            GASRectangleObject *pthis = static_cast<GASRectangleObject *>(fn.ThisPtr);
            GASSERT(pthis);
            GASRect r1;
            GASValue params[GFxRectangle_NumProperties];
            pthis->GetProperties(fn.Env, r1);
            GFxObject_GetRectangleProperties(fn.Env, o, params);
            if (!params[GFxRectangle_X].IsUndefined() && !params[GFxRectangle_Y].IsUndefined() &&
                !params[GFxRectangle_Width].IsUndefined() && !params[GFxRectangle_Height].IsUndefined())
            {
                GASRect r2(params[GFxRectangle_X].ToNumber(fn.Env), params[GFxRectangle_Y].ToNumber(fn.Env),
                           GSize<GASNumber>(params[GFxRectangle_Width].ToNumber(fn.Env),
                                            params[GFxRectangle_Height].ToNumber(fn.Env)));
                fn.Result->SetBool(r1.Contains(r2));
                return;
            }
        }
    }
}

// FUNCTION: 0x009A6DD0
void GASRectangleProto::Equals(const GASFnCall &fn)
{
    bool equal = false;
    if (fn.NArgs > 0)
    {
        GASObject *object = fn.Arg(0).ToObject(fn.Env);
        if (object && object->GetObjectType() == Object_Rectangle)
        {
            CHECK_THIS_PTR(fn, Rectangle, "Rectangle");
            GASRectangleObject *self = static_cast<GASRectangleObject *>(fn.ThisPtr);
            GPtr<GASRectangleObject> other = static_cast<GASRectangleObject *>(object);
            GASRect first, second;
            self->GetProperties(fn.Env, first);
            other->GetProperties(fn.Env, second);
            equal = first == second;
        }
    }
    fn.Result->SetBool(equal);
}

// FUNCTION: 0x009A6EE0
void GASRectangleProto::Inflate(const GASFnCall &fn)
{
    GASValue x, y;
    if (fn.NArgs > 0)
    {
        x = fn.Arg(0);
        if (fn.NArgs > 1)
            y = fn.Arg(1);
    }
    CHECK_THIS_PTR(fn, Rectangle, "Rectangle");
    GASRectangleObject *self = static_cast<GASRectangleObject *>(fn.ThisPtr);
    GASRect rect;
    self->GetProperties(fn.Env, rect);
    GASNumber dx = x.ToNumber(fn.Env);
    GASNumber dy = y.ToNumber(fn.Env);
    rect.Expand(dx, dy);
    self->SetProperties(fn.Env, rect);
}

// FUNCTION: 0x009A6FE0
void GASRectangleProto::InflatePoint(const GASFnCall &fn)
{
    if (fn.NArgs > 0)
    {
        CHECK_THIS_PTR(fn, Rectangle, "Rectangle");
        GASRectangleObject *self = static_cast<GASRectangleObject *>(fn.ThisPtr);
        GASObject *object = fn.Arg(0).ToObject(fn.Env);
        if (!object)
        {
            self->SetProperties(fn.Env->GetSC(), GFxRectangle_NanParams);
            return;
        }
        GASRect rect;
        self->GetProperties(fn.Env, rect);
        GASPoint point;
        GFxObject_GetPointProperties(fn.Env, object, point);
        rect.Expand(point.x, point.y);
        self->SetProperties(fn.Env, rect);
    }
}

// FUNCTION: 0x009A70D0
void GASRectangleProto::Intersects(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Rectangle, "Rectangle");
    bool ret = false;
    GASRectangleObject *pthis = static_cast<GASRectangleObject *>(fn.ThisPtr);
    GASSERT(pthis);
    if (fn.NArgs > 0)
    {
        GASObject *o = fn.Arg(0).ToObject(fn.Env);
        if (o)
        {
            GASRect r1;
            GASValue params[GFxRectangle_NumProperties];
            pthis->GetProperties(fn.Env, r1);
            GFxObject_GetRectangleProperties(fn.Env, o, params);
            GASRect r2(params[GFxRectangle_X].ToNumber(fn.Env), params[GFxRectangle_Y].ToNumber(fn.Env),
                       GSize<GASNumber>(params[GFxRectangle_Width].ToNumber(fn.Env),
                                        params[GFxRectangle_Height].ToNumber(fn.Env)));
            GASRect r3(0, 0, 0, 0);
            r1.IntersectRect(&r3, r2);
            ret = true;
            if (r3.Width() == 0 || r3.Height() == 0)
                ret = false;
        }
    }
    fn.Result->SetBool(ret);
}

// FUNCTION: 0x009A72F0
void GASRectangleProto::IsEmpty(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Rectangle, "Rectangle");
    GASRectangleObject *self = static_cast<GASRectangleObject *>(fn.ThisPtr);
    GASValue values[GFxRectangle_NumProperties];
    self->GetProperties(fn.Env->GetSC(), values);

    bool empty = false;
    if (GASNumberUtil::IsNaN(values[GFxRectangle_Width].ToNumber(fn.Env)) ||
        GASNumberUtil::IsNaN(values[GFxRectangle_Height].ToNumber(fn.Env)))
    {
        empty = true;
    }
    else
    {
        values[GFxRectangle_X].ToNumber(fn.Env);
        values[GFxRectangle_Y].ToNumber(fn.Env);
        GSize<GASNumber> size;
        size.SetWidth(values[GFxRectangle_Width].ToNumber(fn.Env));
        size.SetHeight(values[GFxRectangle_Height].ToNumber(fn.Env));
        empty = GASRect(size).IsEmpty();
    }
    fn.Result->SetBool(empty);
}

// FUNCTION: 0x009A7450
void GASRectangleProto::SetEmpty(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Rectangle, "Rectangle");
    GASRectangleObject *self = static_cast<GASRectangleObject *>(fn.ThisPtr);
    self->SetProperties(fn.Env, GASRect(0, 0, 0, 0));
}

// FUNCTION: 0x009A74B0
static GASValue GFxRectangle_GetTopLeft(GASEnvironment *penv, GASRect r)
{
    GPtr<GASPointObject> pt(new GASPointObject(penv), GPtr<GASPointObject>::Adopt);
    pt->SetProperties(penv, r.TopLeft());
    return GASValue(pt.GetPtr());
}

// FUNCTION: 0x009A7520
static GASValue GFxRectangle_GetBottomRight(GASEnvironment *penv, GASRect r)
{
    GPtr<GASPointObject> pt(new GASPointObject(penv), GPtr<GASPointObject>::Adopt);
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

// FUNCTION: 0x009A6860
void GASRectangleObject::GetProperties(GASEnvironment *penv, GASRect &rect)
{
    GASValue values[GFxRectangle_NumProperties];
    GASStringContext *psc = penv->GetSC();
    GetConstMemberRaw(psc, "x", &values[GFxRectangle_X]);
    GetConstMemberRaw(psc, "y", &values[GFxRectangle_Y]);
    GetConstMemberRaw(psc, "width", &values[GFxRectangle_Width]);
    GetConstMemberRaw(psc, "height", &values[GFxRectangle_Height]);

    GSize<GASNumber> size;
    size.SetWidth(values[GFxRectangle_Width].ToNumber(penv));
    size.SetHeight(values[GFxRectangle_Height].ToNumber(penv));
    GASNumber x = values[GFxRectangle_X].ToNumber(penv);
    GASNumber y = values[GFxRectangle_Y].ToNumber(penv);
    rect.SetRect(x, y, size);
}

// Emits GASRectangleObject::GetObjectType (returns Object_Rectangle = 0x11,
// GASObjectInterface slot 2).

// FUNCTION: 0x009A79F0 GASRectangleObject::GetObjectType

// FUNCTION: 0x009A8440
GASObject *GASRectangleCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    return new GASRectangleObject(penv);
}

// FUNCTION: 0x009A7A00
GASRectangleObject::GASRectangleObject(GASEnvironment *penv)
{
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_Rectangle));
    SetProperties(penv->GetSC(), GFxRectangle_DefaultParams);
}

// FUNCTION: 0x009A7A70
void GASRectangleProto::Clone(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Rectangle, "Rectangle");
    GASRectangleObject *self = static_cast<GASRectangleObject *>(fn.ThisPtr);
    GPtr<GASRectangleObject> result(new GASRectangleObject(fn.Env), GPtr<GASRectangleObject>::Adopt);
    GASValue values[GFxRectangle_NumProperties];
    self->GetProperties(fn.Env->GetSC(), values);
    result->SetProperties(fn.Env->GetSC(), values);
    fn.Result->SetAsObject(result.GetPtr());
}

// FUNCTION: 0x009A7B50
void GASRectangleProto::Intersection(const GASFnCall &fn)
{
    GASRect r3(0, 0, 0, 0);
    CHECK_THIS_PTR(fn, Rectangle, "Rectangle");
    GASRectangleObject *pthis = static_cast<GASRectangleObject *>(fn.ThisPtr);
    GASSERT(pthis);
    if (fn.NArgs > 0)
    {
        GASObject *o = fn.Arg(0).ToObject(fn.Env);
        if (o)
        {
            GASRect r1;
            GASValue params[GFxRectangle_NumProperties];
            pthis->GetProperties(fn.Env, r1);
            GFxObject_GetRectangleProperties(fn.Env, o, params);
            GASRect r2(params[GFxRectangle_X].ToNumber(fn.Env), params[GFxRectangle_Y].ToNumber(fn.Env),
                       GSize<GASNumber>(params[GFxRectangle_Width].ToNumber(fn.Env),
                                        params[GFxRectangle_Height].ToNumber(fn.Env)));
            r1.IntersectRect(&r3, r2);
            if (r3.Width() == 0 || r3.Height() == 0)
                r3.SetRect(0, 0, 0, 0);
        }
    }
    GPtr<GASRectangleObject> r(new GASRectangleObject(fn.Env), GPtr<GASRectangleObject>::Adopt);
    r->SetProperties(fn.Env, r3);
    fn.Result->SetAsObject(r.GetPtr());
}

// FUNCTION: 0x009A7DC0
void GASRectangleProto::Union(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Rectangle, "Rectangle");
    GASRectangleObject *pthis = static_cast<GASRectangleObject *>(fn.ThisPtr);
    GASSERT(pthis);

    GPtr<GASRectangleObject> r(new GASRectangleObject(fn.Env), GPtr<GASRectangleObject>::Adopt);
    fn.Result->SetAsObject(r.GetPtr());

    if (fn.NArgs > 0)
    {
        GASRect r3;
        r3.Left = GASNumberUtil::NaN();
        r3.Top = GASNumberUtil::NaN();
        r3.Right = GASNumberUtil::NaN();
        r3.Bottom = GASNumberUtil::NaN();
        GASObject *o = fn.Arg(0).ToObject(fn.Env);
        if (o)
        {
            GASRect r1;
            GASValue params[GFxRectangle_NumProperties];
            pthis->GetProperties(fn.Env, r1);
            GFxObject_GetRectangleProperties(fn.Env, o, params);
            GSize<GASNumber> sz(params[GFxRectangle_Width].ToNumber(fn.Env),
                                params[GFxRectangle_Height].ToNumber(fn.Env));
            GASNumber x = params[GFxRectangle_X].ToNumber(fn.Env);
            GASNumber y = params[GFxRectangle_Y].ToNumber(fn.Env);
            GASRect r2(x, y, sz.Width + x, sz.Height + y);
            r1.UnionRect(&r3, r2);
            if (GASNumberUtil::IsNaN(params[GFxRectangle_X].ToNumber(fn.Env)))
                r3.Left = GASNumberUtil::NaN();
            if (GASNumberUtil::IsNaN(params[GFxRectangle_Y].ToNumber(fn.Env)))
                r3.Top = GASNumberUtil::NaN();
        }
        r->SetProperties(fn.Env, r3);
    }
    else
    {
        r->SetProperties(fn.Env->GetSC(), GFxRectangle_NanParams);
    }
}

// FUNCTION: 0x009A8030
void GASRectangleProto::GlobalCtor(const GASFnCall &fn)
{
    GPtr<GASRectangleObject> object;
    if (!fn.ThisPtr || fn.ThisPtr->GetObjectType() != Object_Rectangle || fn.ThisPtr->IsBuiltinPrototype())
        object.AdoptPtr(new GASRectangleObject(fn.Env));
    else
        object = static_cast<GASRectangleObject *>(fn.ThisPtr);
    fn.Result->SetAsObject(object);
    if (fn.NArgs > 0)
    {
        GASValue values[GFxRectangle_NumProperties];
        values[0] = fn.Arg(0);
        if (fn.NArgs > 1)
        {
            values[1] = fn.Arg(1);
            if (fn.NArgs > 2)
            {
                values[2] = fn.Arg(2);
                if (fn.NArgs > 3)
                    values[3] = fn.Arg(3);
            }
        }
        object->SetProperties(fn.Env->GetSC(), values);
    }
}

// FUNCTION: 0x009A8180 GASPrototype<GASRectangleObject,GASEnvironment>::GASPrototype

// FUNCTION: 0x009A8390 GASPrototype<GASRectangleObject,GASEnvironment>::~GASPrototype

// FUNCTION: 0x009A8470
GASRectangleProto::GASRectangleProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASRectangleObject>(psc, prototype, constructor)
{
    for (int i = 0; FunctionTable[i].Name; ++i)
    {
        GASRectangleObject::SetMemberRaw(
            psc, psc->CreateConstString(FunctionTable[i].Name),
            GASFunctionRef(*new GASCFunctionObject(psc, prototype, FunctionTable[i].Function)),
            GASPropFlags::PropFlag_DontDelete | GASPropFlags::PropFlag_ReadOnly);
    }
    SetMemberRaw(psc, psc->CreateConstString("left"), GASValue(0), GASPropFlags::PropFlag_DontDelete);
    SetMemberRaw(psc, psc->CreateConstString("top"), GASValue(0), GASPropFlags::PropFlag_DontDelete);
    SetMemberRaw(psc, psc->CreateConstString("right"), GASValue(0), GASPropFlags::PropFlag_DontDelete);
    SetMemberRaw(psc, psc->CreateConstString("bottom"), GASValue(0), GASPropFlags::PropFlag_DontDelete);
    SetMemberRaw(psc, psc->CreateConstString("topLeft"), GASValue(0), GASPropFlags::PropFlag_DontDelete);
    SetMemberRaw(psc, psc->CreateConstString("bottomRight"), GASValue(0), GASPropFlags::PropFlag_DontDelete);
    SetMemberRaw(psc, psc->CreateConstString("size"), GASValue(0), GASPropFlags::PropFlag_DontDelete);
}

const GASNameFunction GASRectangleProto::FunctionTable[] = {
    {"clone", &GASRectangleProto::Clone},
    {"contains", &GASRectangleProto::Contains},
    {"containsPoint", &GASRectangleProto::ContainsPoint},
    {"containsRectangle", &GASRectangleProto::ContainsRectangle},
    {"equals", &GASRectangleProto::Equals},
    {"inflate", &GASRectangleProto::Inflate},
    {"inflatePoint", &GASRectangleProto::InflatePoint},
    {"intersection", &GASRectangleProto::Intersection},
    {"intersects", &GASRectangleProto::Intersects},
    {"isEmpty", &GASRectangleProto::IsEmpty},
    {"offset", &GASRectangleProto::Offset},
    {"offsetPoint", &GASRectangleProto::OffsetPoint},
    {"setEmpty", &GASRectangleProto::SetEmpty},
    {"toString", &GASRectangleProto::ToString},
    {"union", &GASRectangleProto::Union},
    {0, 0}};

// FUNCTION: 0x009A8930
GASFunctionRef GASRectangleCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASRectangleCtorFunction(&sc));
    GPtr<GASObject> proto(new GASRectangleProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor),
                          GPtr<GASObject>::Adopt);
    gc->SetPrototype(GASBuiltin_Rectangle, proto);
    gc->FlashGeomPackage->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_Rectangle), GASValue(ctor));
    return ctor;
}

// FUNCTION: 0x009A8280 GASPrototype<GASRectangleObject,GASEnvironment>::AddInterface
