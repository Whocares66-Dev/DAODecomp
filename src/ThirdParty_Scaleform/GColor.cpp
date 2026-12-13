#include "GColor.h"
#include <math.h>
#include "gfx/GStd.h"

inline UByte blend(Float from, Float to, Float factor)
{
    const Float value = from + factor * (to - from);
    return static_cast<UByte>(static_cast<SInt>(value + 0.5));
}

inline Float Minimum(Float a, Float b)
{
    return a < b ? a : b;
}

// From src/ThirdParty_Scaleform/0x00978290_GColor_Format.cpp
// FUNCTION: 0x00978290
void GColor::Format(char *buffer) const
{
    gfc_sprintf(buffer, 0x200, "RGBA: %d %d %d %d\n", Channels.Red, Channels.Green, Channels.Blue, Channels.Alpha);
}

// From src/ThirdParty_Scaleform/0x009782C0_GColor_SetHSV.cpp
// FUNCTION: 0x009782C0
void GColor::SetHSV(SInt hue, SInt saturation, SInt value)
{
    UInt red = value, green = value, blue = value;
    if (saturation != 0 && hue > -1)
    {
        if (hue >= 360)
            hue %= 360;
        const SInt degreesPerSector = 60;
        const UInt sectorRange = degreesPerSector * 255U;
        const UInt sector = hue / degreesPerSector;
        const SInt degrees = hue % degreesPerSector;
        const UInt minimum = ((255 - saturation) * value * 2 + 255U) / 510;
        if (sector & 1)
        {
            const UInt falling = ((sectorRange - degrees * saturation) * value * 2 + sectorRange) / (sectorRange * 2);
            switch (sector)
            {
            case 1:
                red = falling;
                green = value;
                blue = minimum;
                break;
            case 3:
                red = minimum;
                green = falling;
                blue = value;
                break;
            case 5:
                red = value;
                green = minimum;
                blue = falling;
                break;
            }
        }
        else
        {
            const UInt rising = ((sectorRange - (degreesPerSector - degrees) * saturation) * value * 2 + sectorRange) /
                                (sectorRange * 2);
            switch (sector)
            {
            case 0:
                red = value;
                green = rising;
                blue = minimum;
                break;
            case 2:
                red = minimum;
                green = value;
                blue = rising;
                break;
            case 4:
                red = rising;
                green = minimum;
                blue = value;
                break;
            }
        }
    }
    Channels.Red = static_cast<UByte>(red);
    Channels.Green = static_cast<UByte>(green);
    Channels.Blue = static_cast<UByte>(blue);
}

// From src/ThirdParty_Scaleform/0x00978420_GColor_SetHSV.cpp
// FUNCTION: 0x00978420
void GColor::SetHSV(Float hue, Float saturation, Float value)
{
    Float red, green, blue;
    if (saturation == 0.0f)
    {
        red = green = blue = value;
    }
    else
    {
        if (hue == 1.0f)
            hue = 0.0f;
        else
            hue *= 6.0f;
        const SInt sector = static_cast<SInt>(hue);
        const Float fraction = hue - sector;
        const Float minimum = value * (1.0f - saturation);
        const Float falling = value * (1.0f - fraction * saturation);
        const Float rising = value * (1.0f - (1.0f - fraction) * saturation);
        switch (sector)
        {
        case 0:
            red = value;
            green = rising;
            blue = minimum;
            break;
        case 1:
            red = falling;
            green = value;
            blue = minimum;
            break;
        case 2:
            red = minimum;
            green = value;
            blue = rising;
            break;
        case 3:
            red = minimum;
            green = falling;
            blue = value;
            break;
        case 4:
            red = rising;
            green = minimum;
            blue = value;
            break;
        default:
            red = value;
            green = minimum;
            blue = falling;
            break;
        }
    }
    Channels.Red = static_cast<UByte>(static_cast<SInt>(red * 255.0));
    Channels.Green = static_cast<UByte>(static_cast<SInt>(green * 255.0));
    Channels.Blue = static_cast<UByte>(static_cast<SInt>(blue * 255.0));
}

// From src/ThirdParty_Scaleform/0x009785E0_GColor_GetHSV.cpp
// FUNCTION: 0x009785E0
void GColor::GetHSV(SInt *hue, SInt *saturation, SInt *value) const
{
    const SInt red = Channels.Red, green = Channels.Green, blue = Channels.Blue;
    UInt maximum = red;
    enum
    {
        RedChannel,
        GreenChannel,
        BlueChannel
    } maxChannel = RedChannel;
    if (green > maximum)
    {
        maximum = green;
        maxChannel = GreenChannel;
    }
    if (blue > maximum)
    {
        maximum = blue;
        maxChannel = BlueChannel;
    }
    UInt minimum = red;
    if (green < minimum)
        minimum = green;
    if (blue < minimum)
        minimum = blue;
    const SInt delta = maximum - minimum;
    *value = maximum;
    const UInt saturationByte = maximum ? (delta * 510 + maximum) / (maximum * 2) : 0;
    *saturation = saturationByte;
    if (!saturationByte)
    {
        *hue = 0;
        return;
    }
    switch (maxChannel)
    {
    case RedChannel:
        if (green >= blue)
            *hue = (delta + (green - blue) * 120) / (delta * 2);
        else
            *hue = (delta + (delta - blue + green) * 120) / (delta * 2) + 300;
        break;
    case GreenChannel:
        if (blue > red)
            *hue = (delta + (blue - red) * 120) / (delta * 2) + 120;
        else
            *hue = (delta + (delta - red + blue) * 120) / (delta * 2) + 60;
        break;
    case BlueChannel:
        if (red > green)
            *hue = (delta + (red - green) * 120) / (delta * 2) + 240;
        else
            *hue = (delta + (delta - green + red) * 120) / (delta * 2) + 180;
        break;
    }
}

// From src/ThirdParty_Scaleform/0x00978760_GColor_ConvertHSIToRGB.cpp
// FUNCTION: 0x00978760
void __stdcall GColor::ConvertHSIToRGB(Double hue, Double saturation, Double intensity, Double *outRed,
                                       Double *outGreen, Double *outBlue)
{
    Double red, green, blue;
    if (hue == 0.0)
    {
        red = green = blue = intensity;
    }
    else if (hue > 0.0 && hue < 2.0943951023931957)
    {
        const Double slope = tan(hue - 1.0471975511965979) * (1.0 / sqrt(3.0));
        blue = (1.0 - saturation) * intensity;
        green = (1.5 + 1.5 * slope) * intensity - (1.5 * slope + 0.5) * blue;
        red = 3.0 * intensity - green - blue;
    }
    else if (hue >= 2.0943951023931957 && hue < 4.188790204786391)
    {
        const Double slope = tan(hue - 3.141592653589793) * (1.0 / sqrt(3.0));
        red = (1.0 - saturation) * intensity;
        blue = (1.5 + 1.5 * slope) * intensity - (1.5 * slope + 0.5) * red;
        green = 3.0 * intensity - blue - red;
    }
    else
    {
        const Double slope = tan(hue - 5.235987755982989) * (1.0 / sqrt(3.0));
        green = (1.0 - saturation) * intensity;
        red = (1.5 + 1.5 * slope) * intensity - (1.5 * slope + 0.5) * green;
        blue = 3.0 * intensity - red - green;
    }
    *outRed = red;
    *outGreen = green;
    *outBlue = blue;
}

// From src/ThirdParty_Scaleform/0x00978900_GColor_Blend.cpp
// FUNCTION: 0x00978900
GColor __stdcall GColor::Blend(GColor from, GColor to, Float factor)
{
    GColor result;
    result.Channels.Red = blend(from.Channels.Red, to.Channels.Red, factor);
    result.Channels.Green = blend(from.Channels.Green, to.Channels.Green, factor);
    result.Channels.Blue = blend(from.Channels.Blue, to.Channels.Blue, factor);
    result.Channels.Alpha = blend(from.Channels.Alpha, to.Channels.Alpha, factor);
    return result;
}

// From src/ThirdParty_Scaleform/0x00978AA0_GColor_GetHSV.cpp
// FUNCTION: 0x00978AA0
void GColor::GetHSV(Float *hue, Float *saturation, Float *value) const
{
    const Float red = Channels.Red == 0 ? 0.0f : Channels.Red / 255.0f;
    const Float green = Channels.Green == 0 ? 0.0f : Channels.Green / 255.0f;
    const Float blue = Channels.Blue == 0 ? 0.0f : Channels.Blue / 255.0f;
    const Float minGB = Minimum(green, blue);
    const Float minimum = red < minGB ? red : minGB;
    const Float maxGB = blue < green ? green : blue;
    const Float maximum = maxGB < red ? red : maxGB;
    const Float delta = maximum - minimum;
    *value = maximum;
    if (maximum != 0.0)
    {
        *saturation = delta / maximum;
        if (*saturation == 0.0)
        {
            *hue = 0.0;
            return;
        }
        if (red == maximum)
            *hue = (green - blue) / delta;
        else if (maximum == green)
            *hue = (blue - red) / delta + 2.0;
        else
            *hue = (red - green) / delta + 4.0;
        *hue /= 6.0;
        if (*hue < 0.0)
            *hue += 1.0;
        if (*hue > 1.0)
            *hue -= 1.0;
    }
    else
    {
        *saturation = 0.0;
        *hue = 0.0;
    }
}

// From src/ThirdParty_Scaleform/0x00978C80_GColor_SetHSI.cpp
// FUNCTION: 0x00978C80
void GColor::SetHSI(Float hue, Float saturation, Float intensity)
{
    Double red, green, blue;
    ConvertHSIToRGB(hue, saturation, intensity, &red, &green, &blue);
    Channels.Red = static_cast<UByte>(static_cast<Float>(red) * 255.0);
    Channels.Green = static_cast<UByte>(static_cast<Float>(green) * 255.0);
    Channels.Blue = static_cast<UByte>(static_cast<Float>(blue) * 255.0);
}

// From src/ThirdParty_Scaleform/0x00978D60_GColor_ConvertRGBToHSI.cpp
// FUNCTION: 0x00978D60
void __stdcall GColor::ConvertRGBToHSI(Double red, Double green, Double blue, Double *outHue, Double *outSaturation,
                                       Double *outIntensity)
{
    const Double intensity = (red + green + blue) / 3.0;
    Double saturation;
    if (intensity == 0.0)
        saturation = 1.0;
    else
    {
        Double minimum = red < green ? red : green;
        if (!(blue > minimum))
            minimum = blue;
        saturation = 1.0 - minimum / intensity;
    }
    Double hue;
    if (red == green && green == blue)
    {
        hue = 0.0;
    }
    else
    {
        hue = acos((red - green + red - blue) * 0.5 /
                   sqrt((red - green) * (red - green) + (red - blue) * (green - blue)));
        if (!(green > blue))
            hue = 0.6366197723675814 - hue;
    }
    *outHue = hue;
    *outSaturation = saturation;
    *outIntensity = intensity;
}

// From src/ThirdParty_Scaleform/0x00978E50_GColor_SetHSI.cpp
// FUNCTION: 0x00978E50
void GColor::SetHSI(SInt hue, SInt saturation, SInt intensity)
{
    SetHSI(hue / 360.0f, saturation / 255.0f, intensity / 255.0f);
}

// From src/ThirdParty_Scaleform/0x00978EA0_GColor_GetHSI.cpp
// FUNCTION: 0x00978EA0
void GColor::GetHSI(Float *hue, Float *saturation, Float *intensity) const
{
    Double resultHue, resultSaturation, resultIntensity;
    const Float red = Channels.Red == 0 ? 0.0f : Channels.Red / 255.0f;
    const Float green = Channels.Green == 0 ? 0.0f : Channels.Green / 255.0f;
    const Float blue = Channels.Blue == 0 ? 0.0f : Channels.Blue / 255.0f;
    ConvertRGBToHSI(red, green, blue, &resultHue, &resultSaturation, &resultIntensity);
    *hue = static_cast<Float>(resultHue);
    *saturation = static_cast<Float>(resultSaturation);
    *intensity = static_cast<Float>(resultIntensity);
}

// From src/ThirdParty_Scaleform/0x00978F60_GColor_GetHSI.cpp
// FUNCTION: 0x00978F60
void GColor::GetHSI(SInt *hue, SInt *saturation, SInt *intensity) const
{
    Float hueFloat, saturationFloat, intensityFloat;
    GetHSI(&hueFloat, &saturationFloat, &intensityFloat);
    *hue = static_cast<SInt>(hueFloat * 360.0);
    *saturation = static_cast<SInt>(saturationFloat * 255.0);
    *intensity = static_cast<SInt>(intensityFloat * 255.0);
}
