#include <windows.h>
#include <string>

namespace Math {
class Vector4f {
public:
    Vector4f() : x(0), y(0), z(0), w(1) {}
    ~Vector4f() {}
    static __forceinline const Vector4f& GetOrigin()
    {
        static Vector4f s_vector;
        return s_vector;
    }
    float x, y, z, w;
};
}

struct Vec4Field {
    Vec4Field() : x(0), y(0), z(0), w(0) {}
    float x, y, z, w;
};

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    SynchSafePointer(void* p);
    ~SynchSafePointer();
    int pad[2];
};
}

namespace Renderer {
class IFBGenericSurfaceResource {
public:
    IFBGenericSurfaceResource(const std::wstring& name, int kind);
    virtual void SetAttribute();
    virtual void Create();
    virtual void slot2();
    virtual ~IFBGenericSurfaceResource();
    virtual void slot4();
    virtual void SetFormat(int format);
    char pad[0x54];
};

class FBRenderTargetResource : public IFBGenericSurfaceResource {
public:
    FBRenderTargetResource(const std::wstring& name);
    virtual void SetAttribute();
    virtual void Create();
    virtual void slot2();
    virtual ~FBRenderTargetResource();
    virtual void slot4();
    virtual void SetFormat(int format);
    virtual void SetDepthFormat(int format);
    void InitFields();
    Multithreading::SynchSafePointer<int> sync58;
    Vec4Field vec60;
    int unk70;
};
}

// FUNCTION: 0x00458620
Renderer::FBRenderTargetResource::FBRenderTargetResource(const std::wstring& name)
    : IFBGenericSurfaceResource(name, 0), sync58(0)
{
    const Math::Vector4f& o = Math::Vector4f::GetOrigin();
    vec60 = *(const Vec4Field*)&o;
    unk70 = 1;
    InitFields();
}
