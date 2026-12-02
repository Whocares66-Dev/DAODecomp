#ifndef INC_GFXGRADIENTRAMP_H
#define INC_GFXGRADIENTRAMP_H

// The gradient helpers of GFxStyles.cpp (GFxGradientData::CreateGradientImage
// builds its images with them).

#include <math.h>
#include "gfx/GColor.h"
#include "gfx/GFxStyles.h"

class GFocalRadialGradient
{
  public:
    GFocalRadialGradient() : Radius(100), FocusX(0), FocusY(0)
    {
        updateValues();
    }

    GFocalRadialGradient(Float rArg, Float fxArg, Float fyArg) : Radius(rArg), FocusX(fxArg), FocusY(fyArg)
    {
        updateValues();
    }

    void Init(Float rArg, Float fxArg, Float fyArg)
    {
        Radius = rArg;
        FocusX = fxArg;
        FocusY = fyArg;
        updateValues();
    }

    Float Calculate(Float x, Float y) const;

  private:
    void updateValues();

    Float Radius;
    Float FocusX;
    Float FocusY;
    Float Radius2;
    Float Multiplier;
};

class GFxGradientRamp
{
  public:
    enum
    {
        RampSize = 256
    };

    GFxGradientRamp()
    {
    }
    GFxGradientRamp(const GFxGradientRecord *colorStopsArg, unsigned numColorsArg, Float gammaArg = 1)
    {
        Init(colorStopsArg, numColorsArg, gammaArg);
    }

    void Init(const GFxGradientRecord *colorStops, unsigned numColors, Float gamma = 1);

    const GColor &GetColor(unsigned iArg) const
    {
        return Ramp[(iArg < RampSize) ? iArg : RampSize - 1];
    }

  private:
    struct ColorType
    {
        UInt16 r, g, b, a;
        ColorType()
        {
        }
        ColorType(UInt16 r_Arg, UInt16 g_Arg, UInt16 b_Arg, UInt16 a_Arg) : r(r_Arg), g(g_Arg), b(b_Arg), a(a_Arg)
        {
        }
    };

    static ColorType applyGamma(const GColor &cArg, const UInt16 *gammaLutArg)
    {
        int aVar = cArg.GetAlpha();
        return ColorType(gammaLutArg[cArg.GetRed()], gammaLutArg[cArg.GetGreen()], gammaLutArg[cArg.GetBlue()],
                         UInt16((aVar << 8) | aVar));
    }

    static UByte applyGamma(UInt16 vArg, Float gammaArg); // 0x009CE450

    static GColor blendColors(const ColorType &c1Arg, const ColorType &c2Arg, int ratioArg, int maxRatioArg,
                              Float gammaArg); // 0x009CF030

    static GColor blendColors(const ColorType &c1Arg, const ColorType &c2Arg, int ratioArg, int maxRatioArg)
    {
        maxRatioArg = (maxRatioArg << 8) | maxRatioArg;
        return GColor(UByte(c1Arg.r + int(c2Arg.r - c1Arg.r) * ratioArg / maxRatioArg),
                      UByte(c1Arg.g + int(c2Arg.g - c1Arg.g) * ratioArg / maxRatioArg),
                      UByte(c1Arg.b + int(c2Arg.b - c1Arg.b) * ratioArg / maxRatioArg),
                      UByte(c1Arg.a + int(c2Arg.a - c1Arg.a) * ratioArg / maxRatioArg));
    }

    GColor Ramp[RampSize];
};

#endif
