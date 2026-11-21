#pragma once

namespace Renderer {
class FrameBufferResource {
public:
    FrameBufferResource(void* name, int kind);
    virtual void SetAttribute(wchar_t* name, wchar_t* value) = 0;
    virtual bool IsValid() = 0;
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
}

namespace Renderer {
class FBBackbufferResource : public Renderer::FrameBufferResource {
public:
    virtual void SetAttribute(wchar_t* name, wchar_t* value);  // override slot 0, matched, 0x0045E080
    virtual bool IsValid();  /* override slot 1, not yet matched, named after Renderer::FrameBufferResource::IsValid */
    FBBackbufferResource(void* name, int sizeClass);
    int sizeClass;  // +0x2C own, 2 files
};
}

