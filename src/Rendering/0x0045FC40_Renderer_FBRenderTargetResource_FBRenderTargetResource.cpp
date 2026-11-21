namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    int pad;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

void RemoveAutoClearTarget(void* target);

namespace Renderer {
class FrameBufferResource {
public:
    virtual void SetAttribute() = 0;
    virtual void Create() = 0;
    virtual void OnEvent();
    virtual ~FrameBufferResource() {}
    virtual void BlendFrom();
    int kind;
    int exposeMode;
    std::wstring name;
    bool dirty;
    unsigned char exposed;
    unsigned char animatable;
};

class IFBGenericSurfaceResource : public FrameBufferResource {
public:
    virtual void SetFormat(int format);
    virtual void SetAttribute();
};

class FBRenderTargetResource : public IFBGenericSurfaceResource {
public:
    virtual void SetDepthFormat(int format);
    virtual void SetAttribute();
    virtual void Create();
    virtual ~FBRenderTargetResource();
    virtual void SetFormat(int format);
    void ReleaseTexture();
    int pad0[(0x4C - 0x2C) / 4];
    unsigned unk4C;
    int unk50;
    int unk54;
    Multithreading::SynchSafePointer<int> unk58;
    int pad58[(0x74 - 0x5C) / 4];
    unsigned char unk74;
};
}

// FUNCTION: 0x0045FC40
Renderer::FBRenderTargetResource::~FBRenderTargetResource()
{
    bool d = dirty;
    if (d && (unk4C & 0x80) != 0) {
        RemoveAutoClearTarget(this);
    }
    ReleaseTexture();
}

