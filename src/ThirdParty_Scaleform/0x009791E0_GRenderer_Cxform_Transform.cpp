#include "GRenderer.h"  // verified class header (tools/adopt.py)
class Color {
public:
    unsigned char b, g, r, a;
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
Color GRenderer::Cxform::Transform(unsigned int color)
{
    float a = clamp((float)(int)(color >> 24) * data[6] + data[7]);
    float b = clamp((float)(unsigned char)color * data[4] + data[5]);
    float g = clamp((float)(unsigned char)(color >> 8) * data[2] + data[3]);
    float r = clamp((float)(unsigned char)(color >> 16) * data[0] + data[1]);
    Color result;
    result.r = (unsigned char)r;
    result.g = (unsigned char)g;
    result.b = (unsigned char)b;
    result.a = (unsigned char)a;
    return result;
}
