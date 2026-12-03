// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPoint.h"
#include "gfx/GFxString.h"
#include <math.h>

#include "gfx/GFxNumber.h"

// The properties a new point gets: x and y undefined (NaN).
extern const GASValue GFxPoint_NanParams[GFxPoint_NumProperties] = {GASValue(GASNumberUtil::NaN()),
                                                                    GASValue(GASNumberUtil::NaN())};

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
            point->GetProperties(fn.Env, lhs);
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
    point->GetProperties(fn.Env, position);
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

// FUNCTION: 0x009C6F80
void GASPointProto::normalize(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Point, "Point");
    GASPointObject *point = static_cast<GASPointObject *>(fn.ThisPtr);
    if (fn.NArgs > 0)
    {
        GASValue length(fn.Arg(0));
        GASPoint position;
        point->GetProperties(fn.Env, position);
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
                point->GetProperties(fn.Env, lhs);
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
    GPtr<GASPointObject> result = *new GASPointObject(fn.Env);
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
                point->GetProperties(fn.Env, lhs);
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

// FUNCTION: 0x009C7770 GASPrototype<GASPointObject,GASEnvironment>::GASPrototype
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

// FUNCTION: 0x009C7950 GASPrototype<GASPointObject,GASEnvironment>::~GASPrototype
template GASPrototype<GASPointObject, GASEnvironment>::~GASPrototype();

template GASPrototype<GASPointObject, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                    const GASFunctionRef &);

// FUNCTION: 0x009C7C90
GASFunctionRef GASPointCtorFunction::Register(GASGlobalContext *pgc)
{
    GASStringContext sc(pgc, 8);
    GASFunctionRef ctor(*new GASPointCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASPointProto(&sc, pgc->GetPrototype(GASBuiltin_Object), ctor);
    pgc->SetPrototype(GASBuiltin_Point, proto);
    pgc->FlashGeomPackage->SetMemberRaw(&sc, pgc->GetBuiltin(GASBuiltin_Point), GASValue(ctor));
    return ctor;
}

const GASNameFunction GASPointProto::FunctionTable[] = {
    {"add", &GASPointProto::add},           {"clone", &GASPointProto::clone},
    {"equals", &GASPointProto::equals},     {"normalize", &GASPointProto::normalize},
    {"offset", &GASPointProto::offset},     {"subtract", &GASPointProto::subtract},
    {"toString", &GASPointProto::toString}, {0, 0}};
