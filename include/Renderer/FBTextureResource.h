#pragma once
#include "Renderer/FrameBufferResource.h"
#include <windows.h>
#include "Multithreading/SynchSafePointer.h"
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
