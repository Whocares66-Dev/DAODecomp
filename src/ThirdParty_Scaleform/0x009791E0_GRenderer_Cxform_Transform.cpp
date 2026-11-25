#include "gfx/GRenderer.h"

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
GColor GRenderer::Cxform::Transform(const GColor in) const
{
    float a = clamp((float)(int)(in.Raw >> 24) * M_[3][0] + M_[3][1]);
    float b = clamp((float)(unsigned char)in.Raw * M_[2][0] + M_[2][1]);
    float g = clamp((float)(unsigned char)(in.Raw >> 8) * M_[1][0] + M_[1][1]);
    float r = clamp((float)(unsigned char)(in.Raw >> 16) * M_[0][0] + M_[0][1]);
    GColor result;
    result.Channels.Red = (unsigned char)r;
    result.Channels.Green = (unsigned char)g;
    result.Channels.Blue = (unsigned char)b;
    result.Channels.Alpha = (unsigned char)a;
    return result;
}
