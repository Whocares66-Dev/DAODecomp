#pragma once
#include "Renderer/FrameBufferResource.h"
#include "Graphics/DisplaySettings.h"
#include <wchar.h>
#pragma intrinsic(wcslen)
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
    unsigned int width;
    unsigned int height;
    float widthScale;
    float heightScale;
    int surfaceFormat;
    DisplaySettings backBufferSettings;
};
} // namespace Renderer
