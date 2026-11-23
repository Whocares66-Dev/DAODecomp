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
    char getUnk4() const { return enabled; }
    void setUnk4(char value) { enabled = value; }
    __declspec(property(get=getUnk4, put=setUnk4)) char unk4;
    int unkC;
    std::wstring name;
};
}
