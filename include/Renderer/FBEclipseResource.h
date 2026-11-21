#pragma once
namespace Renderer {
class FrameBufferResource {
public:
    FrameBufferResource(void* name, int kind);
    virtual void SetAttribute(wchar_t* name, wchar_t* value) = 0;
    virtual bool IsValid() = 0;
    virtual void OnEvent(int event);
    virtual ~FrameBufferResource();
    virtual void BlendFrom();
    int kind;
    int exposeMode;
    int unk0C[7];
    unsigned char dirty;
    unsigned char exposed;
    unsigned char animatable;
};
class FBEclipseResource : public FrameBufferResource {
public:
    FBEclipseResource(void* name);
    virtual void SetAttribute(wchar_t* name, wchar_t* value);
    virtual bool IsValid();
    virtual void OnEvent(int event);
    static int IsRegistered(void* key);
    int engineValue;
    float value;
    int pad34[2];
    unsigned char held;
};
}
