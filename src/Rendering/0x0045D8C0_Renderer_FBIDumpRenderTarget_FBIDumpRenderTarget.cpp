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
    virtual ~FrameBufferInstruction() {}
    virtual void Execute() = 0;
    virtual void Refresh();
};

struct FBIDumpData {
    FBIDumpData() { unk4 = 0; unk8 = 13; }
    char unk4;
    int unk8;
};

class FBIDumpRenderTarget : public FBIDumpData, public FrameBufferInstruction {
public:
    FBIDumpRenderTarget(void* target, void* path);
    virtual ~FBIDumpRenderTarget();
    virtual void Execute();
    int unkC;
    std::wstring name;
};
}

// FUNCTION: 0x0045D8C0
Renderer::FBIDumpRenderTarget::FBIDumpRenderTarget(void* target, void* path)
{
    if (target != 0) {
        this->unkC = (int)target;
        this->name = *(std::wstring*)path;
        this->unk4 = 1;
    }
}
