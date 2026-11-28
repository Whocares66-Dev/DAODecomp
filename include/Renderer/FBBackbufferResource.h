#pragma once
#include "Renderer/FrameBufferResource.h"

namespace Renderer
{
class FBBackbufferResource : public Renderer::FrameBufferResource
{
  public:
    virtual void SetAttribute(const wchar_t *name,
                              const wchar_t *value); // override slot 0, matched, 0x0045E080
    virtual bool Create()
    {
        return true;
    }
    FBBackbufferResource(const ECBase::ECString &name, int sizeClass);
    int sizeClass; // +0x2C own, 2 files
};
} // namespace Renderer
