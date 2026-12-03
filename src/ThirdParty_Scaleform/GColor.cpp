#include "GColor.h"
#include <math.h>

unsigned int __cdecl gfc_sprintf(char *dst, unsigned int size, const char *format, ...);

__forceinline unsigned char blend(float a, float b, float t)
{
    float v = a + t * (b - a);
    return (unsigned char)(int)(v + 0.5);
}

__forceinline float Minimum(float a, float b)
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
void GColor::SetHSV(int hue, int saturation, int value)
{
    unsigned r = value, g = value, b = value;
    if (saturation != 0 && hue > -1)
    {
        if (hue >= 360)
            hue += (hue / -360) * 360;
        unsigned i = hue / 60;
        int f = hue % 60;
        unsigned p = ((255 - saturation) * value * 2 + 255U) / 510;
        if (i & 1)
        {
            unsigned q = ((15300 - f * saturation) * value * 2 + 15300U) / 30600;
            switch (i)
            {
            case 1:
                r = q;
                g = value;
                b = p;
                break;
            case 3:
                r = p;
                g = q;
                b = value;
                break;
            case 5:
                r = value;
                g = p;
                b = q;
                break;
            }
        }
        else
        {
            unsigned t = ((15300 - (60 - f) * saturation) * value * 2 + 15300U) / 30600;
            switch (i)
            {
            case 0:
                r = value;
                g = t;
                b = p;
                break;
            case 2:
                r = p;
                g = value;
                b = t;
                break;
            case 4:
                r = t;
                g = p;
                b = value;
                break;
            }
        }
    }
    Channels.Red = r;
    Channels.Green = g;
    Channels.Blue = b;
}

// From src/ThirdParty_Scaleform/0x00978420_GColor_SetHSV.cpp
// FUNCTION: 0x00978420
void GColor::SetHSV(float hue, float saturation, float value)
{
    float r, g, b;
    if (saturation == 0.0f)
    {
        r = g = b = value;
    }
    else
    {
        if (hue == 1.0f)
            hue = 0.0f;
        else
            hue = (float)(hue * 6.0);
        int i = (int)hue;
        float f = hue - i;
        float p = value * (1.0f - saturation);
        float q = value * (1.0f - f * saturation);
        float t = value * (1.0f - (1.0f - f) * saturation);
        switch (i)
        {
        case 0:
            r = value;
            g = t;
            b = p;
            break;
        case 1:
            r = q;
            g = value;
            b = p;
            break;
        case 2:
            r = p;
            g = value;
            b = t;
            break;
        case 3:
            r = p;
            g = q;
            b = value;
            break;
        case 4:
            r = t;
            g = p;
            b = value;
            break;
        default:
            r = value;
            g = p;
            b = q;
            break;
        }
    }
    Channels.Red = (unsigned char)(int)(r * 255.0);
    Channels.Green = (unsigned char)(int)(g * 255.0);
    Channels.Blue = (unsigned char)(int)(b * 255.0);
}

// From src/ThirdParty_Scaleform/0x009785E0_GColor_GetHSV.cpp
// FUNCTION: 0x009785E0
void GColor::GetHSV(int *h, int *s, int *v) const
{
    unsigned b = Channels.Blue, r = Channels.Red, g = Channels.Green;
    unsigned max = r;
    int which = 0;
    if (g > max)
    {
        max = g;
        which = 1;
    }
    if (b > max)
    {
        max = b;
        which = 2;
    }
    unsigned min = r;
    if (g < min)
        min = g;
    if (b < min)
        min = b;
    int delta = max - min;
    *v = max;
    unsigned sat = max ? (delta * 510 + max) / (max * 2) : 0;
    *s = sat;
    if (!sat)
    {
        *h = 0;
        return;
    }
    switch (which)
    {
    case 0:
        if ((int)g >= (int)b)
            *h = (delta + ((int)g - (int)b) * 120) / (delta * 2);
        else
            *h = (delta + (delta - (int)b + (int)g) * 120) / (delta * 2) + 300;
        break;
    case 1:
        if ((int)b > (int)r)
            *h = (delta + ((int)b - (int)r) * 120) / (delta * 2) + 120;
        else
            *h = (delta + (delta - (int)r + (int)b) * 120) / (delta * 2) + 60;
        break;
    case 2:
        if ((int)r > (int)g)
            *h = (delta + ((int)r - (int)g) * 120) / (delta * 2) + 240;
        else
            *h = (delta + (delta - (int)g + (int)r) * 120) / (delta * 2) + 180;
        break;
    }
}

// From src/ThirdParty_Scaleform/0x00978760_GColor_ConvertHSIToRGB.cpp
// FUNCTION: 0x00978760
void __stdcall GColor::ConvertHSIToRGB(double h, double s, double i, double *r, double *g, double *b)
{
    double x, y, z;
    if (h == 0.0)
    {
        x = y = z = i;
    }
    else if (h > 0.0 && h < 2.0943951023931957)
    {
        h = tan(h - 1.0471975511965979);
        double t = h * (1.0 / sqrt(3.0));
        z = (1.0 - s) * i;
        y = (1.5 + 1.5 * t) * i - (1.5 * t + 0.5) * z;
        x = 3.0 * i - y - z;
    }
    else if (h >= 2.0943951023931957 && h < 4.188790204786391)
    {
        h = tan(h - 3.141592653589793);
        double t = h * (1.0 / sqrt(3.0));
        x = (1.0 - s) * i;
        z = (1.5 + 1.5 * t) * i - (1.5 * t + 0.5) * x;
        y = 3.0 * i - z - x;
    }
    else
    {
        h = tan(h - 5.235987755982989);
        double t = h * (1.0 / sqrt(3.0));
        y = (1.0 - s) * i;
        x = (1.5 + 1.5 * t) * i - (1.5 * t + 0.5) * y;
        z = 3.0 * i - x - y;
    }
    *r = x;
    *g = y;
    *b = z;
}

// From src/ThirdParty_Scaleform/0x00978900_GColor_Blend.cpp
// FUNCTION: 0x00978900
GColor __stdcall GColor::Blend(GColor a, GColor b, float t)
{
    GColor result;
    result.Channels.Red = blend((unsigned char)(a.Raw >> 16), (unsigned char)(b.Raw >> 16), t);
    result.Channels.Green = blend((unsigned char)(a.Raw >> 8), (unsigned char)(b.Raw >> 8), t);
    result.Channels.Blue = blend((unsigned char)a.Raw, (unsigned char)b.Raw, t);
    result.Channels.Alpha = blend((unsigned char)(a.Raw >> 24), (unsigned char)(b.Raw >> 24), t);
    return result;
}

// From src/ThirdParty_Scaleform/0x00978AA0_GColor_GetHSV.cpp
// FUNCTION: 0x00978AA0
void GColor::GetHSV(float *h, float *s, float *v) const
{
    float r = !Channels.Red ? 0.0 : Channels.Red / 255.0;
    float g = !Channels.Green ? 0.0 : Channels.Green / 255.0;
    float b = !Channels.Blue ? 0.0 : Channels.Blue / 255.0;
    float min = Minimum(g, b);
    float minimum = r < min ? r : min;
    float max = b < g ? g : b;
    float maximum = max < r ? r : max;
    float delta = maximum - minimum;
    *v = maximum;
    if (maximum != 0.0)
    {
        *s = delta / maximum;
        if (*s == 0.0)
        {
            *h = 0.0;
            return;
        }
        if (r == maximum)
            *h = (g - b) / delta;
        else if (maximum == g)
            *h = (b - r) / delta + 2.0;
        else
            *h = (r - g) / delta + 4.0;
        *h = *h / 6.0;
        if (*h < 0.0)
            *h += 1.0;
        if (*h > 1.0)
            *h -= 1.0;
    }
    else
    {
        *s = 0.0;
        *h = 0.0;
    }
}

// From src/ThirdParty_Scaleform/0x00978C80_GColor_SetHSI.cpp
// FUNCTION: 0x00978C80
void GColor::SetHSI(float hue, float saturation, float intensity)
{
    __declspec(align(64)) double unused;
    double b, g, r;
    ConvertHSIToRGB(hue, saturation, intensity, &r, &g, &b);
    Channels.Red = (unsigned char)((float)r * 255.0);
    Channels.Green = (unsigned char)((float)g * 255.0);
    Channels.Blue = (unsigned char)((float)b * 255.0);
}

// From src/ThirdParty_Scaleform/0x00978D60_GColor_ConvertRGBToHSI.cpp
// FUNCTION: 0x00978D60
void __stdcall GColor::ConvertRGBToHSI(double r, double g, double b, double *h, double *s, double *i)
{
    double intensity = (r + g + b) / 3.0;
    double saturation;
    if (intensity == 0.0)
        saturation = 1.0;
    else
    {
        double m = r < g ? r : g;
        if (!(b > m))
            m = b;
        saturation = 1.0 - m / intensity;
    }
    double hue = 0.0;
    if (r == g && g == b)
    {
        hue = 0.0;
    }
    else
    {
        hue = acos((r - g + r - b) * 0.5 / sqrt((r - g) * (r - g) + (r - b) * (g - b)));
        if (!(g > b))
            hue = 0.6366197723675814 - hue;
    }
    *h = hue;
    *s = saturation;
    *i = intensity;
}

// From src/ThirdParty_Scaleform/0x00978E50_GColor_SetHSI.cpp
// FUNCTION: 0x00978E50
void GColor::SetHSI(int hue, int saturation, int intensity)
{
    SetHSI((float)hue / 360.0f, (float)saturation / 255.0f, (float)intensity / 255.0f);
}

// From src/ThirdParty_Scaleform/0x00978EA0_GColor_GetHSI.cpp
// FUNCTION: 0x00978EA0
void GColor::GetHSI(float *hue, float *saturation, float *intensity) const
{
    __declspec(align(64)) double unused;
    double h, s, i;
    float b = !Channels.Red ? 0.0 : (float)Channels.Red / 255.0;
    float g = !Channels.Green ? 0.0 : (float)Channels.Green / 255.0;
    float r = !Channels.Blue ? 0.0 : (float)Channels.Blue / 255.0;
    ConvertRGBToHSI(b, g, r, &i, &s, &h);
    *hue = (float)i;
    *saturation = (float)s;
    *intensity = (float)h;
}

// From src/ThirdParty_Scaleform/0x00978F60_GColor_GetHSI.cpp
// FUNCTION: 0x00978F60
void GColor::GetHSI(int *hue, int *saturation, int *intensity) const
{
    float h, s, i;
    GetHSI(&h, &s, &i);
    *hue = (int)(h * 360.0);
    *saturation = (int)(s * 255.0);
    *intensity = (int)(i * 255.0);
}
