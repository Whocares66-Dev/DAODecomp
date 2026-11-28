#include "Graphics/MaterialPassParameterLess.h"
#include "Graphics/MaterialParam.h"

// FUNCTION: 0x005039C0
bool Graphics::MaterialPassParameterLess::operator()(MaterialParam *a, MaterialParam *b) const
{
    bool aOn;
    bool bOn;
    if (stage)
    {
        aOn = a->unk8 != 0;
    }
    else
    {
        aOn = a->unkC != 0;
    }
    if (stage)
    {
        bOn = b->unk8 != 0;
    }
    else
    {
        bOn = b->unkC != 0;
    }
    if (aOn != bOn)
    {
        return aOn;
    }
    if (!aOn)
    {
        goto fallback;
    }
    int ka = a->vf18();
    int kb = b->vf18();
    bool a6 = ka == 6;
    bool b6 = kb == 6;
    bool x;
    if (a6 || ka != 1 && ka != 2 && ka != 3 && ka != 4 && ka != 5)
    {
        x = false;
    }
    else
    {
        x = true;
    }
    bool y;
    if (b6 || kb != 1 && kb != 2 && kb != 3 && kb != 4 && kb != 5)
    {
        y = false;
    }
    else
    {
        y = true;
    }
    bool p = a6 || y;
    bool q = b6 || y;
    if (x != y)
    {
        return x;
    }
    if (p != q)
    {
        return p;
    }
    if (p)
    {
        unsigned aw;
        if (stage)
            aw = a->s12;
        else
            aw = a->s18;
        unsigned bw;
        if (stage)
            bw = b->s12;
        else
            bw = b->s18;
        return aw < bw;
    }
fallback:
    return (int)a < (int)b;
}
