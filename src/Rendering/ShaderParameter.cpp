#include "Renderer/ShaderParameter.h"

// FUNCTION: 0x005279D0
Renderer::ShaderParameter::ShaderParameter(ECBase::ECString n, int a7, int a8, Vec4I c, int a13, bool a14, int a15)
    : name(n)
{
    crop.x = c.x;
    crop.y = c.y;
    crop.width = c.z;
    crop.height = c.w;
    imageFormat = a7;
    captureMode = a8;
    imageInfo = reinterpret_cast<ECFileAccess::ImageTextInfo *>(a13);
    saveAsynchronously = a14;
    unk3C = a15;
}
