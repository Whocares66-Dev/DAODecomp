#pragma once
// Renderer::ShaderParameter: a named shader parameter record, 0x40 bytes (the
// element stride of the vector 0x00459DB0 erases `add esi, 0x40`; the
// constructor 0x005279D0 pops 0x40 bytes of by-value arguments and fills
// +0..+0x3F). No virtual functions. Not D3DDriver::ShaderParameter (that one
// has a different layout). The destructor is the implicit one: the vector's
// destroy loop calls only the string destructor (0x004C0DB0) on each element.
#include "ECBase/ECString.h"
#include "Graphics/Rect.h"
#include <stddef.h>

namespace ECFileAccess
{
class ImageTextInfo;
}

namespace Renderer
{
class ShaderParameter
{
  public:
    // inline: the out-of-range element's initializer 0x00ACE6E0 (empty name, -1 at +0x3C)
    ShaderParameter() : name(L""), crop(), imageFormat(0), captureMode(0), unk3C(-1)
    {
    }
    struct Vec4I
    {
        int x, y, z, w;
        Vec4I() : x(0), y(0), z(0), w(0)
        {
        }
    };
    // The string and screenshot save arguments are passed by value.
    ShaderParameter(ECBase::ECString name, int a7, int a8, int a9, int a10, int a11, int a12, int a13, bool a14,
                    int a15); // 0x005279D0, ret 0x40
    ShaderParameter(ECBase::ECString name, int a7, int a8, Vec4I value, ECFileAccess::ImageTextInfo * a13, bool a14,
                    int a15); // 0x005279D0, ret 0x40

    static inline void CopyCrop(Graphics::Rect &dst, const Graphics::Rect &src)
    {
        dst.x = src.x;
        dst.y = src.y;
        dst.width = src.width;
        dst.height = src.height;
    }
    ShaderParameter &operator=(const ShaderParameter &other)
    {
        int ShaderParameter::*const deviceFormatField = &ShaderParameter::unk3C;
        name = other.name;
        CopyCrop(crop, other.crop);
        imageFormat = other.imageFormat;
        captureMode = other.captureMode;
        imageInfo = other.imageInfo;
        saveAsynchronously = other.saveAsynchronously;
        this->*deviceFormatField = other.*deviceFormatField;
        return *this;
    }

    ECBase::ECString name;                  // +0x00
    Graphics::Rect crop;                    // +0x1C: a9..a12 (x, y, width, height)
    int imageFormat;                        // +0x2C: a7
    int captureMode;                        // +0x30: a8
    ECFileAccess::ImageTextInfo *imageInfo; // +0x34: a13
    bool saveAsynchronously;                // +0x38: a14
    // +0x39..+0x3B: nothing proves a field
    int unk3C; // +0x3C: a15
};
typedef char Renderer_ShaderParameter_off_crop[offsetof(ShaderParameter, crop) == 0x1C ? 1 : -1];
typedef char Renderer_ShaderParameter_off_unk3C[offsetof(ShaderParameter, unk3C) == 0x3C ? 1 : -1];
typedef char Renderer_ShaderParameter_size[sizeof(ShaderParameter) == 0x40 ? 1 : -1];
} // namespace Renderer
