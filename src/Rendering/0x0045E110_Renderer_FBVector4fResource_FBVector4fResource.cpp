namespace std {
struct wstring {
    wstring();
    ~wstring();
    int unk[7];
};
}

namespace Math {
class VectorUA4f {
public:
    VectorUA4f(float x, float y, float z, float w);
    VectorUA4f(const VectorUA4f& src);
    float v[4];
};
}

inline void* operator new(unsigned, int* p) { return p; }

namespace Renderer {
class FrameBufferResource {
public:
    FrameBufferResource(const std::wstring& n, int k);
    virtual void SetAttribute() = 0;
    virtual void IsValid() = 0;
    virtual void OnEvent();
    virtual ~FrameBufferResource();
    virtual void BlendFrom();
    int kind;
    int exposeMode;
    std::wstring name;
    unsigned char pad28[4];
};

class FBVector4fResource : public FrameBufferResource {
public:
    FBVector4fResource(const std::wstring& name);
    virtual void SetAttribute();
    virtual void IsValid();
    int vecRaw[4];
};
}

// FUNCTION: 0x0045E110
Renderer::FBVector4fResource::FBVector4fResource(const std::wstring& name)
    : FrameBufferResource(name, 4)
{
    int tmp[4];
    ((Math::VectorUA4f*)vecRaw)->Math::VectorUA4f::VectorUA4f(*new (tmp) Math::VectorUA4f(0.0f, 0.0f, 0.0f, 0.0f));
}
