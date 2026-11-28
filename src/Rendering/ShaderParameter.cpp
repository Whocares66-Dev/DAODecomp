#include "Renderer/ShaderParameter.h"

// FUNCTION: 0x005279D0
Renderer::ShaderParameter::ShaderParameter(ECBase::ECString n, int a7, int a8, int a9, int a10, int a11, int a12,
                                           int a13, bool a14, int a15)
    : name(n)
{
    crop.x = a9;
    crop.y = a10;
    crop.width = a11;
    crop.height = a12;
    imageFormat = a7;
    captureMode = a8;
    imageInfo = reinterpret_cast<ECFileAccess::ImageTextInfo *>(a13);
    saveAsynchronously = a14;
    unk3C = a15;
}
