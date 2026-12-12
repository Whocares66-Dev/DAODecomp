#pragma once
#include "Renderer/FrameBufferResource.h"
namespace Renderer
{
class FBEclipseResource : public FrameBufferResource
{
  public:
    FBEclipseResource(const ECBase::ECString &name);
    virtual void SetAttribute(const wchar_t *name, const wchar_t *value);
    virtual bool Create()
    {
        return dirty;
    }
    virtual void OnEvent(int event);
    static bool IsRegistered(ECBase::ECString *key);
    int engineValue;
    float value;
    int range[2];
    unsigned char held;
};
} // namespace Renderer
