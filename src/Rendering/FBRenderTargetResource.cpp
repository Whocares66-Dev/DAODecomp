#include "VC8StringOperations.h"
#include "Renderer/FBRenderTargetResource.h"
#include "Renderer/FBEclipseResource.h"
#include "Graphics/RenderTarget.h"
#include <windows.h>
#include <sstream>
#include "Graphics/Texture.h" // verified class header (tools/adopt.py)

namespace Math
{
class Vector4f
{
  public:
    Vector4f() : x(0), y(0), z(0), w(1)
    {
    }
    ~Vector4f()
    {
    }
    static __forceinline const Vector4f &GetOrigin()
    {
        static Vector4f s_vector;
        return s_vector;
    }
    float x, y, z, w;
};
} // namespace Math

namespace Graphics
{
void *GetSubmitDriver();
}

template <> std::wstring std::operator+(const std::wstring &, const wchar_t *);
std::wstring FUN_004C3580(const std::wstring &, unsigned);

// LTCG passes the left operand in ECX and the return buffer on the stack.
// A VC8 single-inheritance member pointer expresses that convention.
template <class T> struct LinkedStringOperation
{
    typedef std::wstring(__cdecl *Function)(const std::wstring &, T);
    typedef std::wstring (std::wstring::*Member)(T) const;

    static __forceinline Member Bind(Function operation)
    {
        union {
            Function function;
            Member member;
        } entry;
        entry.function = operation;
        return entry.member;
    }
};

namespace Renderer
{
void *__cdecl GetSharedTarget(void *name);
}

#include "Stub.h"

class AttrObj;
namespace SmartData
{
class Attribute
{
  public:
    AttrObj *Get();
};
} // namespace SmartData

class IAttrValue
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int v4();
    virtual int v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual int v11();
};

namespace Renderer
{
struct FBTextureParam
{
    int pad0[3];
    float value;
};
} // namespace Renderer

void RemoveAutoClearTarget(void *target);

int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

template <> std::wistream &std::wistream::operator>>(float &);
template <> std::basic_stringstream<wchar_t>::~basic_stringstream();
// The executable wraps construction with the default input/output mode.
class WideStringStream
{
  public:
    WideStringStream();
    bool FUN_004D29D0() const;
    std::wstringstream stream;
};

namespace Core
{
class Core
{
  public:
    void WideIostreamClearAndWrite(const wchar_t *value);
};
} // namespace Core

class D3DSurface;

class D3DSub
{
  public:
    virtual void vf00();
    virtual void vf04(int a, int b, unsigned c, unsigned d, float e, float f);
};

class D3DSurface
{
  public:
    virtual void vf00();
    virtual unsigned vf04();
    virtual unsigned vf08();
    float unk4;
    float f8;
    float fC;
    D3DSub *sub10;
};

class D3DDevice
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual D3DSurface *vfD4(void *a, int b, int c);
};

namespace D3DDriver
{
class D3DGraphicsDriverManager
{
  public:
    static D3DGraphicsDriverManager *Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual D3DDevice *vf1C();
};
} // namespace D3DDriver

namespace Graphics
{
class IViewport : public General::Token
{
  public:
    virtual ~IViewport();
    virtual void Set(int x, int y, int width, int height, float minZ, float maxZ);
};
} // namespace Graphics

__forceinline Graphics::IViewport *GetViewport(Graphics::RenderTarget *s)
{
    return (Graphics::IViewport *)s->viewport;
}

__forceinline void ResetViewport(Graphics::RenderTarget *s)
{
    ((Graphics::IViewport *)s->viewport)->Set(0, 0, s->GetWidth(), s->GetHeight(), 0.0f, 1.0f);
}

class AttrObj
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual Graphics::RenderTarget *vf48();
};

namespace Renderer
{
void *GetSharedTarget(void *name);
}

namespace Renderer
{
void RegisterSharedTarget(void *name, Multithreading::SynchSafePointer<int> *handle);
}

namespace Renderer
{
void AddClearedResource(FBRenderTargetResource *effect);
}

// From
// src/Rendering/0x00458620_Renderer_FBRenderTargetResource_FBRenderTargetResource.cpp
// FUNCTION: 0x00458620
Renderer::FBRenderTargetResource::FBRenderTargetResource(const ECBase::ECString &name)
    : IFBGenericSurfaceResource(name, 0), textureHandle(0)
{
    const Math::Vector4f &o = Math::Vector4f::GetOrigin();
    autoClearColor = *(const Vec4Field *)&o;
    clearFlags = 1;
    // Preserve the cleanup state when InitFields is defined in this translation
    // unit.
    void (FBRenderTargetResource::*initialize)() = &FBRenderTargetResource::InitFields;
    (this->*initialize)();
}

// From src/Rendering/0x0045DD80_Renderer_FBRenderTargetResource_InitFields.cpp
// FUNCTION: 0x0045DD80
void Renderer::FBRenderTargetResource::InitFields()
{
    configurationFlags = 0;
    depthFormat = 0x1b;
    renderTarget = 0;
}

// From src/Rendering/0x0045DD90_Renderer_FBRenderTargetResource_SetFormat.cpp
// FUNCTION: 0x0045DD90
void Renderer::FBRenderTargetResource::SetFormat(int format)
{
    configurationFlags |= 1;
    surfaceFormat = format;
}

// From
// src/Rendering/0x0045DDA0_Renderer_FBRenderTargetResource_SetDepthFormat.cpp
// FUNCTION: 0x0045DDA0
void Renderer::FBRenderTargetResource::SetDepthFormat(int format)
{
    configurationFlags |= 2;
    depthFormat = format;
}

// From
// src/Rendering/0x0045DDB0_Renderer_FBRenderTargetResource_ReleaseTexture.cpp
// FUNCTION: 0x0045DDB0
void Renderer::FBRenderTargetResource::ReleaseTexture()
{
    if (renderTarget != 0 && ownsRenderTarget == 1)
    {
        void *drv = Graphics::GetSubmitDriver();
        void **vt = *(void ***)drv;
        ((void(__thiscall *)(void *, int))vt[0xd8 / 4])(drv, (int)renderTarget);
    }
    renderTarget = 0;
    ownsRenderTarget = 0;
}

// From
// src/Rendering/0x0045EC30_Renderer_FBRenderTargetResource_ApplyProperties.cpp
// FUNCTION: 0x0045EC30
bool Renderer::FBRenderTargetResource::ApplyProperties(const wchar_t *name)
{
    ECBase::ECString s(name);
    if (static_cast<unsigned char>(FBEclipseResource::IsRegistered(&s)))
    {
        Stub *st = (Stub *)GetSharedTarget(&s);
        IAttrValue *a = (IAttrValue *)((SmartData::Attribute *)st->GetDword_0x0())->Get();
        width = a->v4();
        height = a->v5();
        SetFormat(a->v11());
        dirty = 1;
        return true;
    }
    return false;
}

// From
// src/Rendering/0x0045ED20_Renderer_FBRenderTargetResource_SetTextureParam8.cpp
// FUNCTION: 0x0045ED20
void Renderer::FBRenderTargetResource::SetTextureParam8(float value)
{
    if (renderTarget)
    {
        ((float *)renderTarget)[2] = value;
    }
}

// From
// src/Rendering/0x0045ED40_Renderer_FBRenderTargetResource_SetTextureParamC.cpp
// FUNCTION: 0x0045ED40
void Renderer::FBRenderTargetResource::SetTextureParamC(float value)
{
    if (renderTarget != 0)
    {
        ((float *)renderTarget)[3] = value;
    }
}

// From
// src/Rendering/0x0045ED60_Renderer_FBRenderTargetResource_SetAutoClear.cpp
// FUNCTION: 0x0045ED60
void Renderer::FBRenderTargetResource::SetAutoClear(float *color)
{
    configurationFlags |= 0x80;
    (*(Color4 *)&autoClearColor) = *(Color4 *)color;
}

// From
// src/Rendering/0x0045FC40_Renderer_FBRenderTargetResource_FBRenderTargetResource.cpp
// FUNCTION: 0x0045FC40
Renderer::FBRenderTargetResource::~FBRenderTargetResource()
{
    bool d = dirty;
    if (d && (configurationFlags & 0x80) != 0)
    {
        RemoveAutoClearTarget(this);
    }
    ReleaseTexture();
}

// From
// src/Rendering/0x00461640_Renderer_FBRenderTargetResource_SetAttribute.cpp
// FUNCTION: 0x00461640
void Renderer::FBRenderTargetResource::SetAttribute(const wchar_t *name, const wchar_t *value)
{
    ((Renderer::IFBGenericSurfaceResource *)this)->Renderer::IFBGenericSurfaceResource::SetAttribute(name, value);
    if (_wcsicmp(name, L"format") == 0)
    {
        configurationFlags |= 1;
    }
    else if (_wcsicmp(name, L"depth") == 0)
    {
        int fmt = 0x1c;
        if (_wcsicmp(value, L"d24x8") == 0)
        {
            fmt = 0x1d;
        }
        depthFormat = fmt;
        if (_wcsicmp(value, L"backbuffer") == 0)
        {
            configurationFlags |= 4;
        }
        else
        {
            configurationFlags |= 2;
        }
    }
    else if (_wcsicmp(name, L"width") == 0)
    {
        if (_wcsicmp(value, L"backbuffer_width") == 0)
        {
            configurationFlags |= 0x20;
        }
    }
    else if (_wcsicmp(name, L"height") == 0)
    {
        if (_wcsicmp(value, L"backbuffer_height") == 0)
        {
            configurationFlags |= 0x40;
        }
    }
    else
    {
        if (_wcsicmp(name, L"shared") == 0)
        {
            if (_wcsicmp(value, L"true") == 0)
            {
                configurationFlags |= 0x10;
                return;
            }
        }
        if (_wcsicmp(name, L"properties") == 0)
        {
            ApplyProperties(value);
        }
        else if (_wcsicmp(name, L"autoclear") == 0)
        {
            configurationFlags |= 0x80;
            WideStringStream ss;
            ((Core::Core *)&ss)->WideIostreamClearAndWrite(value);
            float *p = (float *)&autoClearColor;
            if (!ss.FUN_004D29D0())
            {
                do
                {
                    if (p > (float *)((char *)this + 0x6C))
                        break;
                    ss.stream >> *p;
                    p = p + 1;
                } while (!ss.FUN_004D29D0());
            }
        }
    }
}

// From src/Rendering/0x00461B30_Renderer_FBRenderTargetResource_AdoptShared.cpp
// FUNCTION: 0x00461B30
void Renderer::FBRenderTargetResource::AdoptShared(void *sharedHandle)
{
    if (*(int *)sharedHandle != 0)
    {
        Graphics::Texture *tex = (Graphics::Texture *)((Stub *)sharedHandle)->GetDword_0x0();
        if (tex->GetType() == 1)
        {
            D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
            D3DDevice *dev = mgr->vf1C();
            void *attr = ((SmartData::Attribute *)((Stub *)sharedHandle)->GetDword_0x0())->Get();
            renderTarget = (Graphics::RenderTarget *)dev->vfD4(attr, 0, depthFormat);
            textureHandle = *(const Multithreading::SynchSafePointer<int> *)sharedHandle;
            unsigned uVar4 = renderTarget->GetWidth();
            unsigned uVar5 = renderTarget->GetHeight();
            configurationFlags |= 8;
            height = uVar5;
            width = uVar4;
            ((D3DSurface *)renderTarget)->sub10->vf04(0, 0, uVar4, uVar5, 0.0f, 1.0f);
            ((D3DSurface *)renderTarget)->f8 = widthScale;
            ((D3DSurface *)renderTarget)->fC = heightScale;
            ownsRenderTarget = 1;
            dirty = 1;
        }
    }
}

// From src/Rendering/0x00461C00_Renderer_FBRenderTargetResource_Create.cpp
// FUNCTION: 0x00461C00
bool Renderer::FBRenderTargetResource::Create()
{
    static unsigned s_anonymousCount;
    if (!(configurationFlags & 8))
    {
        if (configurationFlags & 0x10)
        {
            if ((unsigned char)Renderer::FBEclipseResource::IsRegistered(&GetName()))
            {
                AdoptShared(Renderer::GetSharedTarget(&GetName()));
                return *(bool *)&dirty;
            }
        }
        if ((configurationFlags & 3) == 0)
        {
            return false;
        }
        ReleaseTexture();
        TexManager::TextureManager *tm = TexManager::TextureManager::Get();
        unsigned flags = configurationFlags;
        unsigned char fB = (unsigned char)((flags >> 1) & 1);
        unsigned char fA = (unsigned char)((flags >> 2) & 1);
        unsigned cnt = s_anonymousCount;
        s_anonymousCount = cnt + 1;
        AssignTarget(tm, (GetName() + L"_FBE") + (unsigned long)cnt, fB, fA);
        if (textureHandle.target != 0)
        {
            AttrObj *o = ((SmartData::Attribute *)((Stub *)&textureHandle)->GetDword_0x0())->Get();
            if (o != 0)
            {
                renderTarget = o->vf48();
            }
        }
        if (renderTarget != 0)
        {
            dirty = true;
            GetViewport(renderTarget)->Set(0, 0, renderTarget->GetWidth(), renderTarget->GetHeight(), 0.0f, 1.0f);
            renderTarget->widthScale = widthScale;
            renderTarget->heightScale = heightScale;
        }
        if (configurationFlags & 0x10)
        {
            RegisterSharedTarget(&GetName(), &textureHandle);
        }
        if (dirty && (configurationFlags & 0x80) != 0)
        {
            AddClearedResource(this);
        }
    }
    return *(bool *)&dirty;
}
