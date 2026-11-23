#pragma once
#include "Renderer/FrameBufferInstruction.h"
namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& s);
};
}
namespace Renderer {

class FBIDumpRenderTarget : public FrameBufferInstruction {
public:
    FBIDumpRenderTarget(void* target, void* path);
    virtual ~FBIDumpRenderTarget();
    virtual void Execute();
    int unkC;
    std::wstring name;
};
}



