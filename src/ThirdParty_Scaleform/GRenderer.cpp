#include "GRenderer.h"

// FUNCTION: 0x00915B20 TwipsToPixels<float>
template float TwipsToPixels(float);

// FUNCTION: 0x0092AAD0 TwipsToPixels<unsigned int>
template unsigned int TwipsToPixels(unsigned int);

__forceinline float clamp(float x)
{
    float y;
    if (x < 255.0)
        y = x;
    else
        y = 255.0f;
    return y < 0.0f ? 0.0f : y;
}

// SetIdentity and the constructor share one object in the exe (adjacent
// addresses): compiled together, the constructor knows SetIdentity keeps ecx
// (call SetIdentity; mov eax, ecx), as the original does.

unsigned int __cdecl gfc_sprintf(char *buffer, unsigned size, const char *format, ...);

// FUNCTION: 0x00978FC0
void GRenderer::Cxform::Concatenate(const Cxform &other)
{
    M_[0][1] = other.M_[0][1] * M_[0][0] + M_[0][1];
    M_[1][1] = other.M_[1][1] * M_[1][0] + M_[1][1];
    M_[2][1] = other.M_[2][1] * M_[2][0] + M_[2][1];
    M_[3][1] = other.M_[3][1] * M_[3][0] + M_[3][1];
    M_[0][0] = other.M_[0][0] * M_[0][0];
    M_[1][0] = other.M_[1][0] * M_[1][0];
    M_[2][0] = other.M_[2][0] * M_[2][0];
    M_[3][0] = other.M_[3][0] * M_[3][0];
}

// FUNCTION: 0x00979020
void GRenderer::Cxform::Format(char *buffer) const
{
    gfc_sprintf(buffer, 0x200,
                "    *         +\n| %4.4f %4.4f|\n| %4.4f %4.4f|\n| %4.4f "
                "%4.4f|\n| %4.4f %4.4f|\n",
                (double)M_[0][0], (double)M_[0][1], (double)M_[1][0], (double)M_[1][1], (double)M_[2][0],
                (double)M_[2][1], (double)M_[3][0], (double)M_[3][1]);
}

// FUNCTION: 0x00979080
void GRenderer::Cxform::SetIdentity()
{
    M_[0][0] = 1.0f;
    M_[1][0] = 1.0f;
    M_[2][0] = 1.0f;
    M_[3][0] = 1.0f;
    M_[0][1] = 0.0f;
    M_[1][1] = 0.0f;
    M_[2][1] = 0.0f;
    M_[3][1] = 0.0f;
}

// FUNCTION: 0x009790A0
bool GRenderer::Cxform::IsIdentity() const
{
    return M_[0][0] == 1.0f && M_[1][0] == 1.0f && M_[2][0] == 1.0f && M_[3][0] == 1.0f && M_[0][1] == 0.0f &&
           M_[1][1] == 0.0f && M_[2][1] == 0.0f && M_[3][1] == 0.0f;
}

void FUN_009E15D0(UByte *, int, int, int, const UByte *, int, int, int, unsigned);

// FUNCTION: 0x00979100
void __stdcall ResampleImage(UByte *dst, int dstWidth, int dstHeight, int dstPitch, const UByte *src, int srcWidth,
                             int srcHeight, int srcPitch, int type)
{
    switch (type)
    {
    case 0:
        FUN_009E15D0(dst, dstWidth, dstHeight, dstPitch, src, srcWidth, srcHeight, srcPitch, 0);
        break;
    case 1:
        FUN_009E15D0(dst, dstWidth, dstHeight, dstPitch, src, srcWidth, srcHeight, srcPitch, 1);
        break;
    case 2:
        FUN_009E15D0(dst, dstWidth, dstHeight, dstPitch, src, srcWidth, srcHeight, srcPitch, 2);
        break;
    case 3:
        FUN_009E15D0(dst, dstWidth, dstHeight, dstPitch, src, srcWidth, srcHeight, srcPitch, 3);
        break;
    }
}

// FUNCTION: 0x009791D0
GRenderer::Cxform::Cxform()
{
    SetIdentity();
}

// From src/ThirdParty_Scaleform/0x009791E0_GRenderer_Cxform_Transform.cpp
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

// FUNCTION: 0x00A20640
inline GRenderer::~GRenderer()
{
}

#pragma inline_depth(0)
void EmitGRendererDtor(GRenderer *p)
{
    p->GRenderer::~GRenderer();
}
#pragma inline_depth()

GRenderer::Cxform GRenderer::Cxform::Identity;
