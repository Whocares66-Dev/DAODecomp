#include "Graphics/MaterialPassParameterLess.h"
#include "Graphics/MaterialParam.h"

// FUNCTION: 0x005039C0
bool Graphics::MaterialPassParameterLess::operator()(MaterialParam *a, MaterialParam *b) const
{
    bool aOn;
    bool bOn;
    if (stage)
    {
        aOn = a->vertexShaderHandle != 0;
    }
    else
    {
        aOn = a->pixelShaderHandle != 0;
    }
    if (stage)
    {
        bOn = b->vertexShaderHandle != 0;
    }
    else
    {
        bOn = b->pixelShaderHandle != 0;
    }
    if (aOn != bOn)
    {
        return aOn;
    }
    if (!aOn)
    {
        goto fallback;
    }
    int ka = a->GetType();
    int kb = b->GetType();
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
            aw = a->vertexRegister;
        else
            aw = a->pixelRegister;
        unsigned bw;
        if (stage)
            bw = b->vertexRegister;
        else
            bw = b->pixelRegister;
        return aw < bw;
    }
fallback:
    return (int)a < (int)b;
}
