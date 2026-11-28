#pragma once
#include "Renderer/FrameBufferResource.h"
namespace Renderer
{
class FBVector4fResource : public FrameBufferResource
{
  public:
    FBVector4fResource(const ECBase::ECString &name);
    virtual void SetAttribute(const wchar_t *name, const wchar_t *value);
    virtual bool Create()
    {
        return dirty;
    }
    int vecRaw[4];
};
} // namespace Renderer
