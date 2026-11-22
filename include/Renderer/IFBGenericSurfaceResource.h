#pragma once
#include <wchar.h>
#pragma intrinsic(wcslen)
namespace std {
struct wstring {
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
    char data[0x1c];
};
}
struct Triple { int a; int b; int c; };
namespace Renderer {
class FrameBufferResource {
public:
    FrameBufferResource(const std::wstring& name, int kind);
    virtual void SetAttribute(wchar_t* name, wchar_t* value) = 0;
    virtual void IsValid() = 0;
    virtual void OnEvent();
    virtual ~FrameBufferResource();
    virtual void BlendFrom();
    int kind;
    int exposeMode;
    std::wstring name;
    bool dirty;
    bool exposed;
    bool animatable;
};
class IFBGenericSurfaceResource : public FrameBufferResource {
public:
    IFBGenericSurfaceResource(const std::wstring& name, int kind);
    virtual void SetAttribute(wchar_t* name, wchar_t* value);
    virtual void SetFormat(int format);
    void ReadBackBufferSize();
    int ParseSize(wchar_t* text, float* scale);
    int unk2C;
    int unk30;
    float unk34;
    float unk38;
    int unk3C;
    union { Triple cur; struct { int unk40; int unk44; int unk48; }; };
};
}
