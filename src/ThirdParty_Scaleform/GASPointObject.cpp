// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPoint.h"
#include <math.h>

// FUNCTION: 0x009C67D0
void GASPointObject::SetProperties(GASEnvironment* env, const GASPoint& point)
{
    GASStringContext* sc = env->GetSC();
    {
        const GASValue value(point.x);
        SetMemberRaw(sc, sc->GetBuiltin(GASBuiltin_x), value);
    }
    {
        const GASValue value(point.y);
        SetMemberRaw(sc, sc->GetBuiltin(GASBuiltin_y), value);
    }
}

// FUNCTION: 0x009C6F00
bool GASPointObject::GetMember(GASEnvironment* penv, const GASString& name, GASValue* val)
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
