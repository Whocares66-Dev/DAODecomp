#include "VC8StringOperations.h"
#include "Renderer/FBRenderTargetResource.h"
#include "Renderer/FBEclipseResource.h"
#include "Graphics/RenderTarget.h"
#include <windows.h>
#include <sstream>
#include "Graphics/Texture.h" // verified class header (tools/adopt.py)
#include "Graphics/TextureInternal.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DViewport.h"
#include "Math/PointUA4f.h"
#include "WideStringStream.h"

template <> std::wstring std::operator+(const std::wstring &, const wchar_t *);

// The original passes the left operand in ECX and the return buffer on the stack.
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

namespace Renderer
{
void *GetSharedTarget(void *name);
}

// 0x00454F20 is WideStringStream's member (WideStringStream.h), but the address
// library names it Core::WideIostreamClearAndWrite, and the reference check
// wants that name: called under it until the library takes the member's name.
namespace Core
{
class WideIostream
{
  public:
    WideStringStream *WideIostreamClearAndWrite(const wchar_t *text); // 0x00454F20
};
} // namespace Core

__forceinline Graphics::IViewport *GetViewport(Graphics::RenderTarget *s)
{
    return s->viewport;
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
    const Math::PointUA4f &o = Math::PointUA4f::GetOrigin();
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
        Graphics::GetSubmitDriver()->DestroyRenderTarget(renderTarget);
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
        Multithreading::SynchSafePointer<Graphics::Texture> *shared =
            static_cast<Multithreading::SynchSafePointer<Graphics::Texture> *>(GetSharedTarget(&s));
        Graphics::TextureInternal *a = shared->Get()->GetNativeTexture();
        width = a->GetWidth();
        height = a->GetHeight();
        SetFormat(a->vf2C());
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
            reinterpret_cast<Core::WideIostream *>(&ss)->WideIostreamClearAndWrite(value);
            float *p = (float *)&autoClearColor;
            if (!ss.AtEnd())
            {
                do
                {
                    if (p > &autoClearColor.color.a)
                        break;
                    ss.stream >> *p;
                    p = p + 1;
                } while (!ss.AtEnd());
            }
        }
    }
}

// From src/Rendering/0x00461B30_Renderer_FBRenderTargetResource_AdoptShared.cpp
// FUNCTION: 0x00461B30
void Renderer::FBRenderTargetResource::AdoptShared(void *sharedHandle)
{
    Multithreading::SynchSafePointer<Graphics::Texture> *shared =
        static_cast<Multithreading::SynchSafePointer<Graphics::Texture> *>(sharedHandle);
    if (shared->target != 0)
    {
        Graphics::Texture *tex = shared->Get();
        if (tex->GetType() == 1)
        {
            D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
            Graphics::GraphicsDriver *dev = mgr->GetCurrentDriver();
            void *native = shared->Get()->GetNativeTexture();
            renderTarget = dev->CreateTextureRenderTarget(native, 0, depthFormat);
            textureHandle = *(const Multithreading::SynchSafePointer<int> *)sharedHandle;
            unsigned uVar4 = renderTarget->GetWidth();
            unsigned uVar5 = renderTarget->GetHeight();
            configurationFlags |= 8;
            height = uVar5;
            width = uVar4;
            renderTarget->viewport->Set(0, 0, uVar4, uVar5, 0.0f, 1.0f);
            renderTarget->widthScale = widthScale;
            renderTarget->heightScale = heightScale;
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
            Graphics::TextureInternal *o =
                reinterpret_cast<Graphics::Texture *>(textureHandle.Get())->GetNativeTexture();
            if (o != 0)
            {
                renderTarget = static_cast<Graphics::RenderTarget *>(o->GetNativeTexture());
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
