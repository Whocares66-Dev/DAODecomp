#pragma once
#include <math.h>
namespace Renderer {
class FrameBufferResource {
public:
    FrameBufferResource(void* name, int kind);
    virtual void SetAttribute(wchar_t*, wchar_t*) = 0;
    virtual bool IsValid() = 0;
    virtual void OnEvent(int);
    virtual ~FrameBufferResource();
    virtual void BlendFrom(void*, float);
    int kind;
    int exposeMode;
    int nameStorage[7];
    bool dirty;
    bool exposed;
    bool animatable;
};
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
    FBFloat32Resource(void* name);
    virtual void SetAttribute(wchar_t* name, wchar_t* value);
    virtual bool IsValid();
    virtual void OnEvent(int event);
    virtual void BlendFrom(void* other, float duration);
    void SetValue(float v);
    float GetValue();
    float value;
    float rangeMin;
    float rangeMax;
    FloatRamp ramp;
};
}
