// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPoint.h"
#include <math.h>

// FUNCTION: 0x009C66E0 GFxObject_GetPointProperties
void GFxObject_GetPointProperties(GASEnvironment *env, GASObject *object, GASValue props[GFxPoint_NumProperties])
{
    GASStringContext *sc = env->GetSC();
    object->GetMemberRaw(sc, sc->GetBuiltin(GASBuiltin_x), &props[GFxPoint_X]);
    object->GetMemberRaw(sc, sc->GetBuiltin(GASBuiltin_y), &props[GFxPoint_Y]);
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

// FUNCTION: 0x009C6A80 GFxObject_GetPointProperties
void GFxObject_GetPointProperties(GASEnvironment *env, GASObject *object, GASPoint &point)
{
    GASStringContext *sc = env->GetSC();
    GASValue props[GFxPoint_NumProperties];
    object->GetMemberRaw(sc, sc->GetBuiltin(GASBuiltin_x), &(props[GFxPoint_X]));
    object->GetMemberRaw(sc, sc->GetBuiltin(GASBuiltin_y), &(props[GFxPoint_Y]));
    point.SetPoint(props[GFxPoint_X].ToNumber(env), props[GFxPoint_Y].ToNumber(env));
}

// FUNCTION: 0x009C6B20 GASPointObject::GetProperties
void GASPointObject::GetProperties(GASEnvironment *env, GASPoint &point)
{
    GASStringContext *sc = env->GetSC();
    GASValue coord[GFxPoint_NumProperties];
    GetMemberRaw(sc, sc->GetBuiltin(GASBuiltin_x), &coord[0]);
    GetMemberRaw(sc, sc->GetBuiltin(GASBuiltin_y), &coord[1]);
    point.SetPoint(coord[0].ToNumber(env), coord[1].ToNumber(env));
}

// FUNCTION: 0x009C6F00
bool GASPointObject::GetMember(GASEnvironment *penv, const GASString &name, GASValue *val)
{
    if (name == penv->GetBuiltin(GASBuiltin_length))
    {
        GASPoint point;
        GetProperties(penv, point);
        *val = GASValue(sqrt(point.y * point.y + point.x * point.x));
        return true;
    }
    return GASObject::GetMember(penv, name, val);
}

// x = 0, y = 0: what a new Point starts with (0x00C1B470)
static const GASValue GASPointDefaults[GFxPoint_NumProperties] = {GASValue(0), GASValue(0)};

// FUNCTION: 0x009C6730
void GASPointObject::GetProperties(GASStringContext *psc, GASValue params[GFxPoint_NumProperties])
{
    GetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_x), &params[0]);
    GetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_y), &params[1]);
}

// FUNCTION: 0x009C7060
GASPointObject::GASPointObject(GASEnvironment *penv) : GASObject()
{
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_Point));
    SetProperties(penv->GetSC(), GASPointDefaults);
}
