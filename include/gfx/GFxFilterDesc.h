#ifndef INC_GFxFilterDesc_H
#define INC_GFxFilterDesc_H

#include "GTypes.h"
#include "GColor.h"
#include "GRefCount.h"
#include "GTLTypes.h"

class GFxStream;

struct GFxFilterDesc
{
    enum
    {
        MaxFilters = 4
    };

    enum FilterType
    {
        Filter_DropShadow = 0,
        Filter_Blur = 1,
        Filter_Glow = 2,
        Filter_Bevel = 3,
        Filter_GradientGlow = 4,
        Filter_Convolution = 5,
        Filter_AdjustColor = 6,
        Filter_GradientBevel = 7,
    };

    enum FlagsType
    {
        KnockOut = 0x20,
        HideObject = 0x40,
        FineBlur = 0x80
    };

    UInt8 Flags;
    UInt8 BlurX;
    UInt8 BlurY;
    UInt8 Strength;
    SInt16 Angle;
    SInt16 Distance;
    GColor Color;

    void Clear()
    {
        Flags = BlurX = BlurY = 0;
        Strength = 1 << 4;
        Angle = 0;
        Distance = 0;
        Color = 0;
    }
};

struct GFxTextFilter : public GRefCountBase<GFxTextFilter>
{
    UInt8 BlurX;
    UInt8 BlurY;
    UInt8 BlurStrength;
    UInt8 ShadowFlags;
    UInt8 ShadowBlurX;
    UInt8 ShadowBlurY;
    UInt8 ShadowStrength;
    UInt8 ShadowAlpha;
    SInt16 ShadowAngle;
    SInt16 ShadowDistance;
    SInt16 ShadowOffsetX;
    SInt16 ShadowOffsetY;
    GColor ShadowColor;

    GFxTextFilter();

    void SetDefaultShadow()
    {
        BlurX = 0;
        BlurY = 0;
        BlurStrength = 1 << 4;
        ShadowFlags = GFxFilterDesc::FineBlur;
        ShadowBlurX = 4 << 4;
        ShadowBlurY = 4 << 4;
        ShadowStrength = 1 << 4;
        ShadowAlpha = 255;
        ShadowAngle = 450;
        ShadowDistance = 4 * 20;
        ShadowOffsetX = 57;
        ShadowOffsetY = 57;
        ShadowColor = 0;
    }

    static UInt8 FloatToFixed44(Float vArg)
    {
        return UInt8(GTL::gclamp(UInt(vArg * 16.0f + 0.5f), UInt(0), UInt(255)));
    }
    static Float Fixed44toFloat(UInt8 vArg)
    {
        return Float(vArg) / 16.0f;
    }

    void UpdateShadowOffset()
    {
        float angleRadians = (float)ShadowAngle * 3.1415927410125732 / 1800.0;
        double distanceValue = (double)ShadowDistance;
        ShadowOffsetX = (short)(cos(angleRadians) * distanceValue);
        ShadowOffsetY = (short)(sin(angleRadians) * distanceValue);
    }
};

UInt GFx_LoadFilters(GFxStream *pin, GFxFilterDesc *filters);

#endif
