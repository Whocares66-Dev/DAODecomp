#pragma once
#include "Renderer/FrameBufferResource.h"
#include <wchar.h>
#pragma intrinsic(wcslen)
struct Triple
{
    int a;
    int b;
    int c;
};
namespace Renderer
{
class IFBGenericSurfaceResource : public FrameBufferResource
{
  public:
    IFBGenericSurfaceResource(const ECBase::ECString &name, int kind);
    virtual void SetAttribute(const wchar_t *name, const wchar_t *value);
    virtual void SetFormat(int format);
    void ReadBackBufferSize();
    int ParseSize(const wchar_t *text, float *scale);
    int unk2C;
    int unk30;
    float unk34;
    float unk38;
    int unk3C;
    union {
        Triple cur;
        struct
        {
            int unk40;
            int unk44;
            int unk48;
        };
    };
};
} // namespace Renderer
