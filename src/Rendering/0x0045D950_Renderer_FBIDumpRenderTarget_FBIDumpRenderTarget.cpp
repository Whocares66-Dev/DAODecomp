// Candidate for 0x0045D950 Renderer::FBIDumpRenderTarget::~FBIDumpRenderTarget.

namespace std {
template<class T> struct basic_string_stub {};
struct wstring {
    ~wstring();
};
}

namespace Renderer {
class FrameBufferInstruction {
public:
    virtual ~FrameBufferInstruction() {}
    virtual void Execute() = 0;
    virtual void Refresh();
};

class FBIDumpRenderTarget : public FrameBufferInstruction {
public:
    virtual ~FBIDumpRenderTarget();
    virtual void Execute();
    int unk4;
    int unk8;
    int unkC;
    std::wstring name;
};
}

// FUNCTION: 0x0045D950
Renderer::FBIDumpRenderTarget::~FBIDumpRenderTarget()
{
}
