#include "GFxFontData.h"
#include "GFxFontDataCompactedSwf.h"

extern double DAT_00AEBBF8;

extern float DAT_00AE095C;

extern float DAT_00B4CC84;

extern float DAT_00B4CC88;

// FUNCTION: 0x0042F950
int GFxFontDataCompactedSwf::GetColumnCount()
{
    return unk38.flag7C;
}

// From src/ThirdParty_Scaleform/0x0095DD90_FUN_0095DD90.cpp
// FUNCTION: 0x0095DD90
bool GFxFontDataCompactedSwf::vf3C()
{
    return unk7C != 0;
}

// From src/ThirdParty_Scaleform/0x00960060_FUN_00960060.cpp
// FUNCTION: 0x00960060
GFxFontDataCompactedSwf::~GFxFontDataCompactedSwf() throw()
{
}

// From src/ThirdParty_Scaleform/0x009600C0_FUN_009600C0.cpp
#define count unk38.glyphCount
#define denominator unk38.field_0x6c
// FUNCTION: 0x009600C0
float GFxFontDataCompactedSwf::vfunction9(unsigned int index)
{
    if (index != 0xffffffff && index < count)
        return (float)(decoder.FUN_0095ECE0(index) * 1024.0 / (float)denominator);
    return 512.0f;
}

#undef count
#undef denominator
// From src/ThirdParty_Scaleform/0x00960110_FUN_00960110.cpp
// FUNCTION: 0x00960110
float GFxFontDataCompactedSwf::vfunction10(unsigned a, unsigned b)
{
    double f = GFxFont_data.FUN_0095ED40(a, b) * 1024.0;
    float n = (float)(unsigned)GFxFont_data.field_0x6c;
    return (float)(f / n);
}

// From src/ThirdParty_Scaleform/0x00960F70_FUN_00960F70.cpp
// FUNCTION: 0x00960F70
float GFxFontDataCompactedSwf::vfunction11(unsigned index)
{
    if (index != 0xffffffff && index < (unsigned)unk4C)
    {
        unsigned count = unk6C;
        long double value = ((GFxFontDataCompactedSwf *)((char *)this + 0x38))->FUN_009606C0(index);
        value *= DAT_00AEBBF8;
        float denominator = (float)count;
        return (float)(value / denominator);
    }
    return DAT_00B4CC84;
}

// From src/ThirdParty_Scaleform/0x00960FC0_FUN_00960FC0.cpp
// FUNCTION: 0x00960FC0
float GFxFontDataCompactedSwf::vfunction12(unsigned index)
{
    if (index != 0xffffffff && index < (unsigned)unk4C)
    {
        unsigned count = unk6C;
        long double value = ((GFxFontDataCompactedSwf *)((char *)this + 0x38))->FUN_00960770(index);
        value *= DAT_00AEBBF8;
        float denominator = (float)count;
        return (float)(value / denominator);
    }
    return DAT_00B4CC88;
}

// FUNCTION: 0x00961570
static Rect *FUN_00961570(GFxFontDataCompactedSwf *self, unsigned glyphIndex, Rect *prect)
{
    if (glyphIndex != (unsigned)-1 && glyphIndex < self->unk38.glyphCount)
    {
        self->unk38.FUN_00960960(glyphIndex, prect);
    }
    else
    {
        prect->x1 = 0.0f;
        prect->y1 = 0.0f;
        prect->x2 = DAT_00B4CC84;
        prect->y2 = DAT_00B4CC88;
    }
    float denom = (float)self->unk38.field_0x6c;
    prect->x1 = (float)(prect->x1 * 1024.0 / denom);
    prect->y1 = (float)(prect->y1 * 1024.0 / denom);
    prect->x2 = (float)(prect->x2 * 1024.0 / denom);
    prect->y2 = (float)(prect->y2 * 1024.0 / denom);
    return prect;
}

// FUNCTION: 0x009619F0
Rect *GFxFontDataCompactedSwf::vf30(unsigned glyphIndex, Rect *prect)
{
    return FUN_00961570(this, glyphIndex, prect);
}

double DAT_00AEBBF8 = 1024.0;
