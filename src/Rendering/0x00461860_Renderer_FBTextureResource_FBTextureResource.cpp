namespace std {
struct wstring {
    wstring();
    ~wstring();
    wstring& operator=(const wstring&);
    int data[7];
};
}
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    SynchSafePointer(void*);
    ~SynchSafePointer();
    int pad[2];
};
}
namespace Renderer {
class FrameBufferResource {
public:
    FrameBufferResource(const std::wstring&, int);
    virtual void SetAttribute() = 0;
    virtual bool Create() = 0;
    virtual void OnEvent();
    virtual ~FrameBufferResource();
    virtual void BlendFrom();
    int kind, exposeMode;
    std::wstring name;
    bool dirty, exposed, animatable;
};
class FBTextureResource : public FrameBufferResource {
public:
    FBTextureResource(const std::wstring&);
    virtual void SetAttribute();
    virtual bool Create();
    virtual ~FBTextureResource();
    Multithreading::SynchSafePointer<int> sp;
    std::wstring text;
};
}
// FUNCTION: 0x00461860
Renderer::FBTextureResource::FBTextureResource(const std::wstring& name) : FrameBufferResource(name, 2), sp(0) {
    text = name;
}
