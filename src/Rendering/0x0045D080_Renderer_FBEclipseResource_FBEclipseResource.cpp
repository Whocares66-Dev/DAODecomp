// Candidate for 0x0045D080 Renderer::FBEclipseResource::FBEclipseResource.

namespace Renderer {
class FrameBufferResource {
public:
    FrameBufferResource(void* name, int kind);
    virtual void SetAttribute() = 0;
    virtual void IsValid() = 0;
    virtual void OnEvent();
    virtual ~FrameBufferResource();
    virtual void BlendFrom();
    int kind;          // +0x4
    int exposeMode;    // +0x8
    int unk0C[7];      // +0xC name (std::wstring stand-in)
    unsigned char dirty;     // +0x28
    unsigned char exposed;   // +0x29
    unsigned char animatable;// +0x2A
};

class FBEclipseResource : public FrameBufferResource {
public:
    FBEclipseResource(void* name);
    virtual void SetAttribute();
    virtual void IsValid();
    virtual void OnEvent();
    int engineValue;   // +0x2C
    float value;       // +0x30
    int pad34[2];      // +0x34
    unsigned char held;// +0x3C
};
}

// FUNCTION: 0x0045D080
Renderer::FBEclipseResource::FBEclipseResource(void* name)
    : Renderer::FrameBufferResource(name, 5)
{
    this->value = 0.0f;
    this->held = false;
    this->dirty = false;
    this->engineValue = 4;
}
