#pragma once
#include "Renderer/FrameBufferResource.h"
#include <windows.h>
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
class FBTextureResource : public FrameBufferResource {
public:
    FBTextureResource(const std::wstring&);
    virtual void SetAttribute(const wchar_t* name, const wchar_t* value) {}
    virtual bool Create();
    virtual ~FBTextureResource();
    Multithreading::SynchSafePointer<int> sp;
    std::wstring text;
};
}
