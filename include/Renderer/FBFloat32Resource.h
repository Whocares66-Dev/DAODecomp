#pragma once
#include "Renderer/FrameBufferResource.h"
#include <math.h>
namespace Renderer {
struct FloatRamp {
    int pad38[2];
    float duration;
    float current;
    float pad48;
    float elapsed;
    float t;
    bool active;
    FloatRamp() { t = 0.0f; active = false; elapsed = 0.0f; duration = 0.0f; pad48 = 0.0f; }
    void Stop() { active = false; t = 0.0f; elapsed = 0.0f; duration = 0.0f; }
    void Begin(float* from, float* to, float duration);
    void Advance(float dt);
};
class FBFloat32Resource : public FrameBufferResource {
public:
    FBFloat32Resource(const std::basic_string<wchar_t>& name);
    virtual void SetAttribute(const wchar_t* name, const wchar_t* value);
    virtual bool Create() { return dirty; }
    virtual void OnEvent(int event);
    virtual void BlendFrom(FrameBufferResource* other, float duration);
    void SetValue(float v);
    float GetValue();
    float value;
    float rangeMin;
    float rangeMax;
    FloatRamp ramp;
};
}
