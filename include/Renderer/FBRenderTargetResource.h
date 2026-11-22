#pragma once
#pragma auto_inline(off)

namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring();
    wstring(const wchar_t*);
    ~wstring();
    wstring operator+(const wchar_t*);
    wstring FUN_004C3580(unsigned);
    const wchar_t* c_str() const;
};
}

class ResourceHandle {
public:
    void* target;
    bool weak;
    ResourceHandle& operator=(const ResourceHandle&);
    void operator=(void*);
};

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    SynchSafePointer(void*);
    ~SynchSafePointer() { Release(); }
    void Release();
    int raw;
    int unk4;
};
}

struct Vec4Field {
    Vec4Field() : x(0), y(0), z(0), w(0) {}
    float x, y, z, w;
};

namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    Multithreading::SynchSafePointer<int> CreateRenderTarget(
        void*, int, int, int, int, unsigned char, unsigned char, unsigned char);
};
}

namespace Graphics { class RenderTarget; }

namespace Renderer {
struct Color4 {
    int r, g, b, a;
    Color4& operator=(const Color4& o) {
        r = o.r; g = o.g; b = o.b; a = o.a;
        return *this;
    }
};

class FrameBufferResource {
public:
    FrameBufferResource(const std::wstring&, int);
    virtual void SetAttribute(const wchar_t*, const wchar_t*) = 0;
    virtual bool Create() = 0;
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
    IFBGenericSurfaceResource(const std::wstring&, int);
    virtual void SetAttribute(const wchar_t*, const wchar_t*);
    virtual ~IFBGenericSurfaceResource() {}
    virtual void SetFormat(int);

    int unk2C;
    int unk30;
    float unk34;
    float unk38;
    int unk3C;
    int pad40[3];
};

class FBEclipseResource {
public:
    static bool IsRegistered(void*);
};

class FBRenderTargetResource : public IFBGenericSurfaceResource {
public:
    FBRenderTargetResource(const std::wstring&);
    virtual void SetAttribute(const wchar_t*, const wchar_t*);
    virtual bool Create();
    virtual ~FBRenderTargetResource();
    virtual void SetFormat(int);
    virtual void SetDepthFormat(int);

    void InitFields();
    void ReleaseTexture();
    bool ApplyProperties(const wchar_t*);
    void SetTextureParam8(float);
    void SetTextureParamC(float);
    void SetAutoClear(float*);
    void AdoptShared(void*);

    __forceinline std::wstring& GetName() { return name; }
    __forceinline void AssignTarget(TexManager::TextureManager* tm,
        const std::wstring& n, unsigned char fB, unsigned char fA) {
        int mode = unk3C;
        int height = unk30;
        int width = unk2C;
        (*(ResourceHandle*)&sync58) = *(ResourceHandle*)&tm->CreateRenderTarget(
            (void*)&n, width, height, 1, mode, fB, fA, 0);
    }

    unsigned unk4C;
    int unk50;
    Graphics::RenderTarget* unk54;
    Multithreading::SynchSafePointer<int> sync58;
    Vec4Field vec60;
    int unk70;
    unsigned char unk74;
};
}
