#pragma once
namespace std {
struct wstring {
    wstring();
    ~wstring();
    int unk[7];
};
}
namespace Renderer {
class FrameBufferResource {
public:
    FrameBufferResource(const std::wstring& n, int k);
    virtual void SetAttribute(wchar_t* name, wchar_t* value) = 0;
    virtual bool IsValid();
    virtual void OnEvent();
    virtual ~FrameBufferResource();
    virtual void BlendFrom();
    int kind;
    int exposeMode;
    std::wstring name;
    unsigned char dirty;
    unsigned char exposed;
    unsigned char animatable;
    unsigned char pad2b;
};
class FBVector4fResource : public FrameBufferResource {
public:
    FBVector4fResource(const std::wstring& name);
    virtual void SetAttribute(wchar_t* name, wchar_t* value);
    int vecRaw[4];
};
}
