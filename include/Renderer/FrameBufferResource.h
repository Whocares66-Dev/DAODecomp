#pragma once
#include "Renderer/ClearColor.h"
#include "ECBase/ECString.h"

namespace Renderer
{
class FrameBufferResource
{
  public:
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
    ClearColor GetClearColor() const;
    bool IsValid();

    int kind;
    int exposeMode;
    ECBase::ECString name;
    bool dirty;
    bool exposed;
    bool animatable;
};
} // namespace Renderer
