namespace std {
struct wstring {
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
    char data[0x1c];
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

// FUNCTION: 0x004557D0
Renderer::FrameBufferResource::FrameBufferResource(const std::wstring& n, int k) : kind(k), exposeMode(2) {
    dirty = false;
    exposed = false;
    animatable = false;
    name = n;
}
