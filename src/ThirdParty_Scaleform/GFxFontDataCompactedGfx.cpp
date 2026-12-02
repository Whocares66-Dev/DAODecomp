#include "GFxFontData.h"
#include "GFxFontDataCompactedGfx.h"

struct Helper
{
    int pad[12];
    float FUN_00960880(int value);
};

extern float DAT_00B4CC84;
extern float DAT_00B4CC88;

// From src/ThirdParty_Scaleform/0x0095E7C0_FUN_0095E7C0.cpp
// FUNCTION: 0x0095E7C0
bool GFxFontDataCompactedGfx::vf3C()
{
    return data.unk44 != 0;
}

// From src/ThirdParty_Scaleform/0x00960150_FUN_00960150.cpp
// FUNCTION: 0x00960150
GFxFontDataCompactedGfx::~GFxFontDataCompactedGfx() throw()
{
}

// From src/ThirdParty_Scaleform/0x009601C0_FUN_009601C0.cpp
// FUNCTION: 0x009601C0
float GFxFontDataCompactedGfx::vfunction9(unsigned index)
{
    if (index == -1)
        return 512.0f;
    unsigned char *p = (unsigned char *)(data.unk48 + index * 8 + 2);
    p += (unsigned)data.unk40->bytes;
    unsigned value = (short)(p[1] << 8) | p[0];
    return (float)((float)value * 1024.0 / (float)unk64);
}

// From src/ThirdParty_Scaleform/0x00960230_FUN_00960230.cpp
// FUNCTION: 0x00960230
float GFxFontDataCompactedGfx::vfunction10(unsigned a, unsigned b)
{
    return (float)(data.FUN_0095EEF0(a, b) * 1024.0 / (float)unk64);
}

// From src/ThirdParty_Scaleform/0x009610A0_FUN_009610A0.cpp
// FUNCTION: 0x009610A0
float GFxFontDataCompactedGfx::vfunction11(unsigned p)
{
    if (p == -1)
        return 512.0f;
    int i = unk64;
    double g = data.FUN_009607E0(p) * 1024.0;
    float d = (float)(unsigned int)i;
    return (float)(g / d);
}

// From src/ThirdParty_Scaleform/0x009610F0_FUN_009610F0.cpp
// FUNCTION: 0x009610F0
float GFxFontDataCompactedGfx::vfunction12(unsigned param_2)
{
    if (param_2 == -1)
        return DAT_00B4CC88;
    int count = field_0x64;
    return ((Helper *)((char *)this + 0x30))->FUN_00960880(param_2) * 1024.0f / (unsigned int)count;
}

// FUNCTION: 0x009615F0
static Rect *FUN_009615F0(GFxFontDataCompactedGfx *self, unsigned glyphIndex, Rect *prect)
{
    if (glyphIndex != (unsigned)-1 && glyphIndex < (unsigned)self->data.unk44)
    {
        self->data.FUN_00960B20(glyphIndex, prect);
    }
    else
    {
        prect->x1 = 0.0f;
        prect->y1 = 0.0f;
        prect->x2 = DAT_00B4CC84;
        prect->y2 = DAT_00B4CC88;
    }
    float denom = (float)self->unk64;
    prect->x1 = (float)(prect->x1 * 1024.0 / denom);
    prect->y1 = (float)(prect->y1 * 1024.0 / denom);
    prect->x2 = (float)(prect->x2 * 1024.0 / denom);
    prect->y2 = (float)(prect->y2 * 1024.0 / denom);
    return prect;
}

// FUNCTION: 0x00961B70
Rect *GFxFontDataCompactedGfx::vf30(unsigned glyphIndex, Rect *prect)
{
    return FUN_009615F0(this, glyphIndex, prect);
}

float DAT_00B4CC84 = 512.0f;
float DAT_00B4CC88 = 1024.0f;
