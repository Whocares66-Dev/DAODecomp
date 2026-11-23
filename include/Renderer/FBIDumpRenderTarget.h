#pragma once

// Keep the base constructor used by the dump instruction and its slot-1 name.
#define public public: FrameBufferInstruction() : enabled(0), unk8(13) {} public
#define _purecall Execute
#include "Renderer/FrameBufferInstruction.h"
#undef _purecall
#undef public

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
inline FrameBufferInstruction::~FrameBufferInstruction() {}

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
