#pragma once
#include "ECBase/ECString.h"

namespace Renderer
{
class FrameBufferResource
{
  public:
    enum Kind
    {
        KindRenderTarget = 0,
        KindBackbuffer = 1,
        KindTexture = 2,
        KindFloat32 = 3,
        KindVector4f = 4,
        KindEclipse = 5
    };

    FrameBufferResource(const ECBase::ECString &name, int kind);
    virtual void SetAttribute(const wchar_t *name, const wchar_t *value) = 0;
    virtual bool Create() = 0;
    virtual void OnEvent(int event)
    {
    }
    virtual ~FrameBufferResource()
    {
    }
    virtual void BlendFrom(FrameBufferResource *other, float duration)
    {
    }
    bool IsValid();

    int kind;
    int exposeMode;
    ECBase::ECString name;
    bool dirty;
    bool exposed;
    bool animatable;
};
} // namespace Renderer
