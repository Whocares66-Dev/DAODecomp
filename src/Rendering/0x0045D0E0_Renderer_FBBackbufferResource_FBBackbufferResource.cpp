// Candidate for 0x0045D0E0 Renderer::FBBackbufferResource::FBBackbufferResource.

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
    void* name[7];
    unsigned char dirty;
    unsigned char exposed;
    unsigned char animatable;
};

class FBBackbufferResource : public FrameBufferResource {
public:
    FBBackbufferResource(void* name, int sizeClass);
    virtual void SetAttribute();
    virtual void IsValid();
    int sizeClass;
};
}

// FUNCTION: 0x0045D0E0
Renderer::FBBackbufferResource::FBBackbufferResource(void* name, int sizeClass)
    : FrameBufferResource(name, 1)
{
    this->sizeClass = sizeClass;
}
