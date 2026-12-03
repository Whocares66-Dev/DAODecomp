// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPoint.h"
#include "gfx/GFxNumber.h"
#include <math.h>

extern const GASValue GFxPoint_NanParams[GFxPoint_NumProperties];

const GASNameFunction GASPointCtorFunction::StaticFunctionTable[] = {
    {"interpolate", &GASPointCtorFunction::interpolate},
    {"distance", &GASPointCtorFunction::distance},
    {"polar", &GASPointCtorFunction::polar},
    {0, 0}};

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
        point = *new GASPointObject(call.Env);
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
