// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPoint.h"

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
