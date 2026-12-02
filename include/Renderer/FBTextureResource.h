#pragma once
#include "Renderer/FrameBufferResource.h"
#include <windows.h>
#include "Multithreading/SynchSafePointer.h"
namespace Graphics
{
class Texture;
}
namespace Renderer
{
class FBTextureResource : public FrameBufferResource
{
  public:
    FBTextureResource(const ECBase::ECString &);
    virtual void SetAttribute(const wchar_t *name, const wchar_t *value)
    {
    }
    virtual bool Create();
    virtual ~FBTextureResource();
    Multithreading::SynchSafePointer<Graphics::Texture> sp;
    ECBase::ECString text;
};
} // namespace Renderer
