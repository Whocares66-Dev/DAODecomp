namespace Renderer {
class FrameBufferResource {
public:
    FrameBufferResource(void* name, int kind);
    virtual void SetAttribute() = 0;
    virtual void IsValid() = 0;
    virtual void OnEvent();
    virtual ~FrameBufferResource();
    virtual void BlendFrom();
    int kind;
    int exposeMode;
    int nameStorage[7];
    bool dirty;
    bool exposed;
    bool animatable;
};

struct Ramp {
    float duration;
    int pad44;
    float pad48;
    float elapsed;
    float t;
    bool active;
    Ramp() { t = 0.0f; active = false; elapsed = 0.0f; duration = 0.0f; pad48 = 0.0f; }
};

class FBFloat32Resource : public FrameBufferResource {
public:
    FBFloat32Resource(void* name);
    virtual void SetAttribute();
    virtual void IsValid();
    virtual void OnEvent();
    virtual void BlendFrom();
    float value;
    float rangeMin;
    float rangeMax;
    int pad38[2];
    Ramp ramp;
};
}

// FUNCTION: 0x0045F180
Renderer::FBFloat32Resource::FBFloat32Resource(void* name)
    : FrameBufferResource(name, 3), value(0.0f), rangeMin(0.0f), rangeMax(0.0f)
{
    dirty = false;
}
