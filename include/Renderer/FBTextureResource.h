#pragma once
#include <windows.h>
namespace std {
struct wstring {
    wstring();
    wstring(const wchar_t*);
    ~wstring();
    wstring& operator=(const wstring&);
    int data[7];
};
}
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    SynchSafePointer(void*);
    void Release();
    ~SynchSafePointer() { Release(); }
    void operator=(const SynchSafePointer<int>&);
    void* ptr;
    int unk4;
};
}
namespace Renderer {
class FrameBufferResource {
public:
    FrameBufferResource(const std::wstring&, int);
    virtual void SetAttribute() = 0;
    virtual bool Create() = 0;
    virtual void OnEvent();
    virtual ~FrameBufferResource() {}
    virtual void BlendFrom();
    int kind, exposeMode;
    std::wstring name;
    bool dirty, exposed, animatable;
};
class FBTextureResource : public FrameBufferResource {
public:
    FBTextureResource(const std::wstring&);
    virtual void SetAttribute();
    virtual bool Create();
    virtual ~FBTextureResource();
    Multithreading::SynchSafePointer<int> sp;
    std::wstring text;
};
}
#define handle sp
#define unk34 text.data
#define texHandle text.data[5]
