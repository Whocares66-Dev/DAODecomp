// Candidate for 0x004558D0 Renderer::FrameBufferResource::~FrameBufferResource. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
struct wstring {
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
    int pad[7];
};
}

namespace Renderer {
class FrameBufferResource {
public:
    FrameBufferResource(const std::wstring& name, int kind);
    virtual void SetAttribute(int a) = 0;
    virtual void IsValid(int a) = 0;
    virtual void OnEvent(int a);
    virtual ~FrameBufferResource();
    virtual void BlendFrom(int a);
    int kind;
    int exposeMode;
    std::wstring name;
    bool dirty;
    bool exposed;
    bool animatable;
};
}

// FUNCTION: 0x004558D0
Renderer::FrameBufferResource::~FrameBufferResource() {
}
