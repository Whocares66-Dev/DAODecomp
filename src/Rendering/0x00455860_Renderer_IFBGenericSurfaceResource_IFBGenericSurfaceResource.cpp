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

namespace Renderer {
class IFBGenericSurfaceResource : public FrameBufferResource {
public:
    IFBGenericSurfaceResource(const std::wstring& name, int kind);
    virtual void SetAttribute(int a);
    virtual void SetFormat(int format);
    void ReadBackBufferSize();

    int unk2C;
    float unk30;
    float unk34;
    float unk38;
};
}

// FUNCTION: 0x00455860
Renderer::IFBGenericSurfaceResource::IFBGenericSurfaceResource(const std::wstring& name, int kind)
    : FrameBufferResource(name, kind)
{
    unk34 = -1.0f;
    unk38 = -1.0f;
    ReadBackBufferSize();
}
