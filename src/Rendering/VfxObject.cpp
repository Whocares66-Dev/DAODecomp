#include "VfxObject.h"

// From src/Rendering/0x007E9C40_VfxObject_SetScale.cpp
// FUNCTION: 0x007E9C40
void VfxObject::SetScale(float s)
{
    VfxTarget *t = tint.GetTarget();
    if (t != 0)
    {
        VfxSub *sub = t->mid->sub;
        if (sub != 0)
        {
            sub->SetScaleValue(s);
        }
    }
}

// From src/Rendering/0x007E9C70_VfxObject_SetTint.cpp
// FUNCTION: 0x007E9C70
void VfxObject::SetTint(void *p)
{
    VfxTarget *t = tint.GetTarget();
    if (t != 0)
    {
        VfxSub *s = t->mid->sub;
        if (s != 0)
        {
            s->SetTintValue(p);
            return;
        }
    }
}
