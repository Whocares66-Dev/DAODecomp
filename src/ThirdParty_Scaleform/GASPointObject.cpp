// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPoint.h"
#include <math.h>

// FUNCTION: 0x009C66E0 GFxObject_GetPointProperties
void GFxObject_GetPointProperties(GASEnvironment *penv, GASObject *pobj, GASValue params[GFxPoint_NumProperties])
{
    GASStringContext *psc = penv->GetSC();
    pobj->GetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_x), &params[GFxPoint_X]);
    pobj->GetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_y), &params[GFxPoint_Y]);
}

// FUNCTION: 0x009C6770 GASPointObject::SetProperties
void GASPointObject::SetProperties(GASStringContext *psc, const GASValue params[GFxPoint_NumProperties])
{
    SetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_x), params[GFxPoint_X]);
    SetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_y), params[GFxPoint_Y]);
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
void GFxObject_GetPointProperties(GASEnvironment *penv, GASObject *pobj, GASPoint &pt)
{
    GASStringContext *psc = penv->GetSC();
    GASValue params[GFxPoint_NumProperties];
    pobj->GetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_x), &(params[GFxPoint_X]));
    pobj->GetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_y), &(params[GFxPoint_Y]));
    pt.SetPoint(params[GFxPoint_X].ToNumber(penv), params[GFxPoint_Y].ToNumber(penv));
}

// FUNCTION: 0x009C6B20 GASPointObject::GetProperties
void GASPointObject::GetProperties(GASEnvironment *penv, GASPoint &pt)
{
    GASStringContext *psc = penv->GetSC();
    GASValue params[GFxPoint_NumProperties];
    GetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_x), &(params[GFxPoint_X]));
    GetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_y), &(params[GFxPoint_Y]));
    pt.SetPoint(params[GFxPoint_X].ToNumber(penv), params[GFxPoint_Y].ToNumber(penv));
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

// FUNCTION: 0x009C7060
GASPointObject::GASPointObject(GASEnvironment *penv) : GASObject()
{
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_Point));
    SetProperties(penv->GetSC(), GASPointDefaults);
}

// FUNCTION: 0x009C6730
void GASPointObject::GetProperties(GASStringContext *psc, GASValue params[GFxPoint_NumProperties])
{
    GetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_x), &params[0]);
    GetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_y), &params[1]);
}
