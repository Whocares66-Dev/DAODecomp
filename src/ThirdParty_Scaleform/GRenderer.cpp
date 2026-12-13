#include "GRenderer.h"
#include "GResizeImage.h"
#include "gfx/GStd.h"

// FUNCTION: 0x00978FC0
void GRenderer::Cxform::Concatenate(const Cxform &other)
{
    for (UInt i = 0; i < 4; ++i)
        M_[i][1] = other.M_[i][1] * M_[i][0] + M_[i][1];
    for (UInt i = 0; i < 4; ++i)
        M_[i][0] = other.M_[i][0] * M_[i][0];
}

// FUNCTION: 0x00979020
void GRenderer::Cxform::Format(char *buffer) const
{
    gfc_sprintf(buffer, 0x200,
                "    *         +\n"
                "| %4.4f %4.4f|\n"
                "| %4.4f %4.4f|\n"
                "| %4.4f %4.4f|\n"
                "| %4.4f %4.4f|\n",
                M_[0][0], M_[0][1], M_[1][0], M_[1][1], M_[2][0], M_[2][1], M_[3][0], M_[3][1]);
}

// FUNCTION: 0x00979080
void GRenderer::Cxform::SetIdentity()
{
    for (UInt i = 0; i < 4; ++i)
        M_[i][0] = 1.0f;
    for (UInt i = 0; i < 4; ++i)
        M_[i][1] = 0.0f;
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
    return GColor(UByte(GTL::gclamp(in.GetRed() * M_[0][0] + M_[0][1], 0.0f, 255.0f)),
                  UByte(GTL::gclamp(in.GetGreen() * M_[1][0] + M_[1][1], 0.0f, 255.0f)),
                  UByte(GTL::gclamp(in.GetBlue() * M_[2][0] + M_[2][1], 0.0f, 255.0f)),
                  UByte(GTL::gclamp(in.GetAlpha() * M_[3][0] + M_[3][1], 0.0f, 255.0f)));
}

// FUNCTION: 0x00AD4560 `dynamic initializer for 'GRenderer::Cxform::Identity''
GRenderer::Cxform GRenderer::Cxform::Identity;
