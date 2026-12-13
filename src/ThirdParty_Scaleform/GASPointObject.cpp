// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPoint.h"
#include "gfx/GFxString.h"
#include "gfx/GFxNumber.h"
#include <math.h>

// x = 0, y = 0: what a new Point starts with (0x00C1B470)
// FUNCTION: 0x00AD4610 `dynamic initializer for 'GASPointDefaults''
// FUNCTION: 0x00AD91B0 `dynamic atexit destructor for 'GASPointDefaults''
static const GASValue GASPointDefaults[GFxPoint_NumProperties] = {GASValue(0), GASValue(0)};

// The properties a new point gets: x and y undefined (NaN).
// FUNCTION: 0x00AD4620 `dynamic initializer for 'GFxPoint_NanParams''
// FUNCTION: 0x00AD91E0 `dynamic atexit destructor for 'GFxPoint_NanParams''
extern const GASValue GFxPoint_NanParams[GFxPoint_NumProperties] = {GASValue(GASNumberUtil::NaN()),
                                                                    GASValue(GASNumberUtil::NaN())};

const GASNameFunction GASPointCtorFunction::StaticFunctionTable[] = {
    {"interpolate", &GASPointCtorFunction::interpolate},
    {"distance", &GASPointCtorFunction::distance},
    {"polar", &GASPointCtorFunction::polar},
    {0, 0}};

// FUNCTION: 0x009C66E0 GFxObject_GetPointProperties
void GFxObject_GetPointProperties(GASEnvironment *env, GASObject *object, GASValue props[GFxPoint_NumProperties])
{
    GASStringContext *sc = env->GetSC();
    object->GetMemberRaw(sc, sc->GetBuiltin(GASBuiltin_x), &props[GFxPoint_X]);
    object->GetMemberRaw(sc, sc->GetBuiltin(GASBuiltin_y), &props[GFxPoint_Y]);
}

// FUNCTION: 0x009C6730
void GASPointObject::GetProperties(GASStringContext *psc, GASValue params[GFxPoint_NumProperties])
{
    GetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_x), &params[0]);
    GetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_y), &params[1]);
}

// FUNCTION: 0x009C6770 GASPointObject::SetProperties
void GASPointObject::SetProperties(GASStringContext *sc, const GASValue props[GFxPoint_NumProperties])
{
    SetMemberRaw(sc, sc->GetBuiltin(GASBuiltin_x), props[GFxPoint_X]);
    SetMemberRaw(sc, sc->GetBuiltin(GASBuiltin_y), props[GFxPoint_Y]);
}

// FUNCTION: 0x009C67D0
void GASPointObject::SetProperties(GASEnvironment *env, const GASPoint &point)
{
    GASStringContext *sc = env->GetSC();
    {
        const GASValue value(point.x);
        SetMemberRaw(sc, sc->GetBuiltin(GASBuiltin_x), value);
    }
    {
        const GASValue value(point.y);
        SetMemberRaw(sc, sc->GetBuiltin(GASBuiltin_y), value);
    }
}

// FUNCTION: 0x009C6870
void GASPointCtorFunction::distance(const GASFnCall &fn)
{
    fn.Result->SetNumber(GASNumberUtil::NaN());
    if (fn.NArgs > 1)
    {
        GASObject *first = fn.Arg(0).ToObject(fn.Env);
        GASObject *second = fn.Arg(1).ToObject(fn.Env);
        if (first && second)
        {
            if (first->GetObjectType() != Object_Point && second->GetObjectType() != Object_Point)
            {
                fn.Result->SetUndefined();
                return;
            }

            GASValue p[GFxPoint_NumProperties];
            GASValue q[GFxPoint_NumProperties];
            GFxObject_GetPointProperties(fn.Env, first, p);
            GFxObject_GetPointProperties(fn.Env, second, q);
            GASValue dx(q[GFxPoint_X]);
            dx.Sub(fn.Env, p[GFxPoint_X]);
            dx.Mul(fn.Env, dx);
            GASValue dy(q[GFxPoint_Y]);
            dy.Sub(fn.Env, p[GFxPoint_Y]);
            dy.Mul(fn.Env, dy);
            dx.Add(fn.Env, dy);
            GASNumber result = GASValue(sqrt(dx.ToNumber(fn.Env))).ToNumber(fn.Env);
            fn.Result->SetNumber(result);
        }
    }
}

// FUNCTION: 0x009C6A80 GFxObject_GetPointProperties
void GFxObject_GetPointProperties(GASEnvironment *env, GASObject *object, GASPoint &point)
{
    GASStringContext *sc = env->GetSC();
    GASValue props[GFxPoint_NumProperties];
    object->GetMemberRaw(sc, sc->GetBuiltin(GASBuiltin_x), &(props[GFxPoint_X]));
    object->GetMemberRaw(sc, sc->GetBuiltin(GASBuiltin_y), &(props[GFxPoint_Y]));
    point.SetPoint(props[GFxPoint_X].ToNumber(env), props[GFxPoint_Y].ToNumber(env));
}

// FUNCTION: 0x009C6B20 GASObject::GetPointProperties
void GASObject::GetPointProperties(GASEnvironment *env, GASPoint &point)
{
    GASStringContext *sc = env->GetSC();
    GASValue coord[GFxPoint_NumProperties];
    GetMemberRaw(sc, sc->GetBuiltin(GASBuiltin_x), &coord[GFxPoint_X]);
    GetMemberRaw(sc, sc->GetBuiltin(GASBuiltin_y), &coord[GFxPoint_Y]);
    point.SetPoint(coord[GFxPoint_X].ToNumber(env), coord[GFxPoint_Y].ToNumber(env));
}

// FUNCTION: 0x009C6BC0
void GASPointProto::equals(const GASFnCall &fn)
{
    bool equal = false;
    if (fn.NArgs > 0)
    {
        GASObject *other = fn.Arg(0).ToObject(fn.Env);
        if (other && other->GetObjectType() == Object_Point)
        {
            CHECK_THIS_PTR(fn, Point, "Point");
            GASPointObject *point = static_cast<GASPointObject *>(fn.ThisPtr);
            GASPoint rhs, lhs;
            point->GetPointProperties(fn.Env, lhs);
            GFxObject_GetPointProperties(fn.Env, other, rhs);
            equal = lhs.x == rhs.x && lhs.y == rhs.y;
        }
    }
    fn.Result->SetBool(equal);
}

// FUNCTION: 0x009C6C90
void GASPointProto::offset(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Point, "Point");
    GASPointObject *point = static_cast<GASPointObject *>(fn.ThisPtr);
    GASValue x, y;
    if (fn.NArgs > 0)
    {
        x = fn.Arg(0);
        if (fn.NArgs > 1)
            y = fn.Arg(1);
    }
    GASPoint position;
    point->GetPointProperties(fn.Env, position);
    position.x += x.ToNumber(fn.Env);
    position.y += y.ToNumber(fn.Env);
    point->SetProperties(fn.Env, position);
}

// FUNCTION: 0x009C6D80
void GASPointProto::toString(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Point, "Point");
    GASPointObject *point = static_cast<GASPointObject *>(fn.ThisPtr);
    if (point)
    {
        GASValue values[GFxPoint_NumProperties];
        point->GetProperties(fn.Env->GetSC(), values);
        GASString strings[GFxPoint_NumProperties] = {values[GFxPoint_X].ToString(fn.Env, 6),
                                                     values[GFxPoint_Y].ToString(fn.Env, 6)};
        GFxString text;
        text += "(x=";
        text += strings[GFxPoint_X].ToCStr();
        text += ", y=";
        text += strings[GFxPoint_Y].ToCStr();
        text += ")";
        fn.Result->SetString(fn.Env->CreateString(text));
    }
}

// FUNCTION: 0x009C6F00
bool GASPointObject::GetMember(GASEnvironment *penv, const GASString &name, GASValue *val)
{
    if (name == penv->GetBuiltin(GASBuiltin_length))
    {
        GASPoint point;
        GetPointProperties(penv, point);
        *val = GASValue(sqrt(point.y * point.y + point.x * point.x));
        return true;
    }
    return GASObject::GetMember(penv, name, val);
}

// FUNCTION: 0x009C6F80
void GASPointProto::normalize(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Point, "Point");
    GASPointObject *point = static_cast<GASPointObject *>(fn.ThisPtr);
    if (fn.NArgs > 0)
    {
        GASValue length(fn.Arg(0));
        GASPoint position;
        point->GetPointProperties(fn.Env, position);
        GASNumber target = length.ToNumber(fn.Env);
        GASNumber scale = target / sqrt(position.y * position.y + position.x * position.x);
        position.x *= scale;
        position.y *= scale;
        point->SetProperties(fn.Env, position);
    }
    else
    {
        point->SetProperties(fn.Env->GetSC(), GFxPoint_NanParams);
    }
}

// FUNCTION: 0x009C7060
GASPointObject::GASPointObject(GASEnvironment *penv) : GASObject()
{
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_Point));
    SetProperties(penv->GetSC(), GASPointDefaults);
}

// FUNCTION: 0x009C70D0
void GASPointProto::add(const GASFnCall &fn)
{
    GASPointObject *result = new GASPointObject(fn.Env);
    if (fn.NArgs > 0)
    {
        GASObject *other = fn.Arg(0).ToObject(fn.Env);
        if (other)
        {
            if (!fn.CheckThisPtr(Object_Point))
            {
                fn.ThisPtrError("Point", NULL, 0);
                if (result)
                    result->Release();
            }
            else
            {
                GASPointObject *point = static_cast<GASPointObject *>(fn.ThisPtr);
                GASPoint lhs, rhs;
                point->GetPointProperties(fn.Env, lhs);
                GFxObject_GetPointProperties(fn.Env, other, rhs);
                lhs.x += rhs.x;
                lhs.y += rhs.y;
                result->SetProperties(fn.Env, lhs);
                goto setResult;
            }
            return;
        }
    }
    result->SetProperties(fn.Env->GetSC(), GFxPoint_NanParams);
setResult:
    fn.Result->SetAsObject(result);
    if (result)
        result->Release();
}

// FUNCTION: 0x009C7200
void GASPointProto::clone(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Point, "Point");
    GASPointObject *point = static_cast<GASPointObject *>(fn.ThisPtr);
    GPtr<GASPointObject> result(new GASPointObject(fn.Env), GPtr<GASPointObject>::Adopt);
    GASValue values[GFxPoint_NumProperties];
    GASStringContext *context = fn.Env->GetSC();
    point->GetProperties(context, values);
    result->SetProperties(context, values);
    fn.Result->SetAsObject(result);
}

// FUNCTION: 0x009C72D0
void GASPointProto::subtract(const GASFnCall &fn)
{
    GASPointObject *result = new GASPointObject(fn.Env);
    if (fn.NArgs > 0)
    {
        GASObject *other = fn.Arg(0).ToObject(fn.Env);
        if (other)
        {
            if (!fn.CheckThisPtr(Object_Point))
            {
                fn.ThisPtrError("Point", NULL, 0);
                if (result)
                    result->Release();
            }
            else
            {
                GASPointObject *point = static_cast<GASPointObject *>(fn.ThisPtr);
                GASPoint lhs, rhs;
                point->GetPointProperties(fn.Env, lhs);
                GFxObject_GetPointProperties(fn.Env, other, rhs);
                lhs.x = (-rhs.x) + lhs.x;
                lhs.y = (-rhs.y) + lhs.y;
                result->SetProperties(fn.Env, lhs);
                goto setResult;
            }
            return;
        }
    }
    result->SetProperties(fn.Env->GetSC(), GFxPoint_NanParams);
setResult:
    fn.Result->SetAsObject(result);
    if (result)
        result->Release();
}

// FUNCTION: 0x009C7400
void GASPointCtorFunction::interpolate(const GASFnCall &fn)
{
    GASPointObject *result = new GASPointObject(fn.Env);
    bool success = false;
    if (fn.NArgs > 2)
    {
        GASObject *first = fn.Arg(0).ToObject(fn.Env);
        GASObject *second = fn.Arg(1).ToObject(fn.Env);
        GASValue factor(fn.Arg(2));
        if (first && second)
        {
            GASPoint p, q, position;
            GFxObject_GetPointProperties(fn.Env, first, p);
            GFxObject_GetPointProperties(fn.Env, second, q);
            GASNumber t = factor.ToNumber(fn.Env);
            position.x = (p.x - q.x) * t + q.x;
            position.y = (p.y - q.y) * t + q.y;
            result->SetProperties(fn.Env, position);
            success = true;
        }
    }
    if (!success)
        result->SetProperties(fn.Env->GetSC(), GFxPoint_NanParams);
    fn.Result->SetAsObject(result);
    if (result)
        result->Release();
}

// FUNCTION: 0x009C7550
void GASPointCtorFunction::polar(const GASFnCall &fn)
{
    GASPointObject *result = new GASPointObject(fn.Env);
    if (fn.NArgs > 1)
    {
        GASValue radiusValue(fn.Arg(0));
        GASValue angleValue(fn.Arg(1));
        GASNumber radius = radiusValue.ToNumber(fn.Env);
        GASNumber angle = angleValue.ToNumber(fn.Env);
        GASPoint position;
        position.x = cos(angle) * radius;
        position.y = sin(angle) * radius;
        result->SetProperties(fn.Env, position);
    }
    else
    {
        result->SetProperties(fn.Env->GetSC(), GFxPoint_NanParams);
    }
    fn.Result->SetAsObject(result);
    if (result)
        result->Release();
}

// FUNCTION: 0x009C7660 GASPointProto::GlobalCtor
void GASPointProto::GlobalCtor(const GASFnCall &call)
{
    GPtr<GASPointObject> point;
    if (call.ThisPtr && call.ThisPtr->GetObjectType() == GASObject::Object_Point && !call.ThisPtr->IsBuiltinPrototype())
        point = static_cast<GASPointObject *>(call.ThisPtr);
    else
        point.AdoptPtr(new GASPointObject(call.Env));
    call.Result->SetAsObject(point.GetPtr());

    if (call.NArgs > 0)
    {
        GASValue props[GFxPoint_NumProperties];
        props[GFxPoint_X] = call.Arg(0);
        if (call.NArgs > 1)
        {
            props[GFxPoint_Y] = call.Arg(1);
        }
        point->SetProperties(call.Env->GetSC(), props);
    }
}

// FUNCTION: 0x009C7770 GASPrototype<GASPointObject,GASEnvironment>::GASPrototype

// FUNCTION: 0x009C7860
bool GASObject::GetMember(GASEnvironment *penv, const GASString &name, GASValue *val)
{
    return GetMemberRaw(penv->GetSC(), name, val);
}

// FUNCTION: 0x009C7950 GASPrototype<GASPointObject,GASEnvironment>::~GASPrototype

// FUNCTION: 0x009C79E0
GASPointProto::GASPointProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASPointObject>(psc, prototype, constructor)
{
    for (int i = 0; FunctionTable[i].Name; ++i)
    {
        GASPointObject::SetMemberRaw(psc, psc->CreateConstString(FunctionTable[i].Name),
                                     GASFunctionRef(*new GASCFunctionObject(psc, prototype, FunctionTable[i].Function)),
                                     GASPropFlags::PropFlag_DontDelete | GASPropFlags::PropFlag_ReadOnly);
    }
    SetMemberRaw(psc, psc->CreateConstString("length"), GASValue(0), GASPropFlags::PropFlag_DontDelete);
}

// FUNCTION: 0x009C7BB0
GASPointCtorFunction::GASPointCtorFunction(GASStringContext *psc) : GASCFunctionObject(GASPointProto::GlobalCtor)
{
    for (unsigned i = 0; StaticFunctionTable[i].Name; ++i)
    {
        SetConstMemberRaw(psc, StaticFunctionTable[i].Name, GASValue(StaticFunctionTable[i].Function),
                          GASPropFlags::PropFlag_Mask);
    }
}

// FUNCTION: 0x009C7C60 GASPointCtorFunction::CreateNewObject
GASObject *GASPointCtorFunction::CreateNewObject(GASEnvironment *env) const
{
    return new GASPointObject(env);
}

// FUNCTION: 0x009C7C90
GASFunctionRef GASPointCtorFunction::Register(GASGlobalContext *pgc)
{
    GASStringContext sc(pgc, 8);
    GASFunctionRef ctor(*new GASPointCtorFunction(&sc));
    GPtr<GASObject> proto(new GASPointProto(&sc, pgc->GetPrototype(GASBuiltin_Object), ctor), GPtr<GASObject>::Adopt);
    pgc->SetPrototype(GASBuiltin_Point, proto);
    pgc->FlashGeomPackage->SetMemberRaw(&sc, pgc->GetBuiltin(GASBuiltin_Point), GASValue(ctor));
    return ctor;
}

const GASNameFunction GASPointProto::FunctionTable[] = {
    {"add", &GASPointProto::add},           {"clone", &GASPointProto::clone},
    {"equals", &GASPointProto::equals},     {"normalize", &GASPointProto::normalize},
    {"offset", &GASPointProto::offset},     {"subtract", &GASPointProto::subtract},
    {"toString", &GASPointProto::toString}, {0, 0}};

// FUNCTION: 0x009C7880 GASPrototype<GASPointObject,GASEnvironment>::DoesImplement
