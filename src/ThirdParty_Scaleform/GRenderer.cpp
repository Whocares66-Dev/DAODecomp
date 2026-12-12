#include "GRenderer.h"
#include "GResizeImage.h"
#include "gfx/GStd.h"

inline float clamp(float x)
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

// FUNCTION: 0x00979100
void GSTDCALL GRenderer::ResizeImage(UByte *dst, int dstWidth, int dstHeight, int dstPitch, const UByte *src,
                                     int srcWidth, int srcHeight, int srcPitch, ResizeImageType type)
{
    switch (type)
    {
    case ResizeRgbToRgb:
        GResizeImageDispatch(dst, dstWidth, dstHeight, dstPitch, src, srcWidth, srcHeight, srcPitch, GResizeRgbToRgb);
        break;
    case ResizeRgbaToRgba:
        GResizeImageDispatch(dst, dstWidth, dstHeight, dstPitch, src, srcWidth, srcHeight, srcPitch, GResizeRgbaToRgba);
        break;
    case ResizeRgbToRgba:
        GResizeImageDispatch(dst, dstWidth, dstHeight, dstPitch, src, srcWidth, srcHeight, srcPitch, GResizeRgbToRgba);
        break;
    case ResizeGray:
        GResizeImageDispatch(dst, dstWidth, dstHeight, dstPitch, src, srcWidth, srcHeight, srcPitch, GResizeGray);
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

// FUNCTION: 0x00AD4560 `dynamic initializer for 'GRenderer::Cxform::Identity''
GRenderer::Cxform GRenderer::Cxform::Identity;
