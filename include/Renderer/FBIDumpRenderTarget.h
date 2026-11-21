#pragma once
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
class FrameBufferInstruction {
public:
    FrameBufferInstruction() { *(char*)((char*)this + 4) = 0; *(int*)((char*)this + 8) = 13; }
    virtual ~FrameBufferInstruction() {}
    virtual void Execute() = 0;
    virtual void Refresh();
};
class FBIDumpRenderTarget : public FrameBufferInstruction {
public:
    FBIDumpRenderTarget(void* target, void* path);
    virtual ~FBIDumpRenderTarget();
    virtual void Execute();
    char unk4;
    int unk8;
    int unkC;
    std::wstring name;
};
}



