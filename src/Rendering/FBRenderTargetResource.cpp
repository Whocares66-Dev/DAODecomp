// The original translation unit of the object 0x00461B30..0x00461EB0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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

struct FBTextureParam
{
    int pad0[3];
    float value;
};

} // namespace Renderer

void RemoveAutoClearTarget(void *target);

int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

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
void RegisterSharedTarget(const ECBase::ECString &name, Multithreading::SynchSafePointer<int> *handle);

void AddClearedResource(void *effect);

} // namespace Renderer

#include "Renderer/FBTextureResource.h"
#include "TexManager/TextureManager.h"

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

static __forceinline void AssignTargetCanon(Renderer::FBRenderTargetResource *self, TexManager::TextureManager *tm,
                                            const ECBase::ECString &n, unsigned char fB, unsigned char fA)
{
    int mode = self->surfaceFormat;
    int targetHeight = self->height;
    int targetWidth = self->width;
    *reinterpret_cast<TexManager::TextureManager::TexturePtr *>(&self->textureHandle) =
        tm->CreateRenderTarget(&n, targetWidth, targetHeight, 1, mode, fB, fA, 0);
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
        AssignTargetCanon(this, tm, (GetName() + L"_FBE") + (unsigned long)cnt, fB, fA);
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
            RegisterSharedTarget(GetName(), &textureHandle);
        }
        if (dirty && (configurationFlags & 0x80) != 0)
        {
            AddClearedResource(this);
        }
    }
    return *(bool *)&dirty;
}

// From src/Rendering/0x00461E10_Renderer_FBTextureResource_Create.cpp
// FUNCTION: 0x00461E10
bool Renderer::FBTextureResource::Create()
{
    if (text.size() != 0)
    {
        sp = TexManager::TextureManager::Get()->Load(text, 1, 0);
        if (sp.target != 0)
        {
            this->dirty = 1;
            return true;
        }
    }
    return false;
}
