#include "GRenderer.h"  // verified class header (tools/adopt.py)
class Color {
public:
    unsigned char b, g, r, a;
};

class GRenderer_Cxform {
public:
    float m[8];
    Color Transform(unsigned int color);
};

__forceinline float clamp(float x)
{
    float y;
    if (x < 255.0)
        y = x;
    else
        y = 255.0f;
    return y < 0.0f ? 0.0f : y;
}

// FUNCTION: 0x009791E0
Color GRenderer_Cxform::Transform(unsigned int color)
{
    float a = clamp((float)(int)(color >> 24) * m[6] + m[7]);
    float b = clamp((float)(unsigned char)color * m[4] + m[5]);
    float g = clamp((float)(unsigned char)(color >> 8) * m[2] + m[3]);
    float r = clamp((float)(unsigned char)(color >> 16) * m[0] + m[1]);
    Color result;
    result.r = (unsigned char)r;
    result.g = (unsigned char)g;
    result.b = (unsigned char)b;
    result.a = (unsigned char)a;
    return result;
}
