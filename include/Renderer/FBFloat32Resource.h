#pragma once
#include "Renderer/FrameBufferResource.h"
#include <math.h>
#include "FloatRamp.h"
namespace Renderer
{
class FBFloat32Resource : public FrameBufferResource
{
  public:
    FBFloat32Resource(const ECBase::ECString &name);
    virtual void SetAttribute(const wchar_t *name, const wchar_t *value);
    virtual bool Create()
    {
        return dirty;
    }
    virtual void OnEvent(int event);
    virtual void BlendFrom(FrameBufferResource *other, float duration);
    void SetValue(float v);
    float GetValue();
    float value;
    float rangeMin;
    float rangeMax;
    FloatRamp ramp;
};
} // namespace Renderer
