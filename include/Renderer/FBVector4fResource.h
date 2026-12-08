#pragma once
#include "Renderer/FrameBufferResource.h"
#include "Math/VectorUA4f.h"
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
    Math::VectorUA4f value;
};
} // namespace Renderer
