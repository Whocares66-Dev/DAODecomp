#pragma once
#include "Renderer/FrameBufferResource.h"
#include "Renderer/IFBGenericSurfaceResource.h"
#include "Multithreading/SynchSafePointer.h"
#include "TexManager/TextureManager.h"
#include <string.h>

struct Vec4Field
{
    Vec4Field()
    {
        color.r = 0.0f;
        color.g = 0.0f;
        color.b = 0.0f;
        color.a = 0.0f;
    }
    Vec4Field &operator=(const float *rgba)
    {
        memcpy(&color, rgba, sizeof(color));
        return *this;
    }
    Renderer::ClearColor color;
};

namespace Graphics
{
class RenderTarget;
}

namespace Renderer
{
class FBRenderTargetResource : public IFBGenericSurfaceResource
{
  public:
    FBRenderTargetResource(const std::basic_string<wchar_t> &);
    FBRenderTargetResource(const ECBase::ECString &);
    virtual void SetAttribute(const wchar_t *, const wchar_t *);
    virtual bool Create();
    virtual ~FBRenderTargetResource();
    virtual void SetFormat(int);
    virtual void SetDepthFormat(int);

    void InitFields();
    void ReleaseTexture();
    bool ApplyProperties(const wchar_t *);
    void SetTextureParam8(float);
    void SetTextureParamC(float);
    void SetAutoClear(float *);
    void AdoptShared(Multithreading::SynchSafePointer<Graphics::Texture> *);

    __forceinline ECBase::ECString &GetName()
    {
        return name;
    }

    unsigned configurationFlags;
    int depthFormat;
    Graphics::RenderTarget *renderTarget;
    Multithreading::SynchSafePointer<Graphics::Texture> textureHandle;
    Vec4Field autoClearColor;
    int clearFlags;
    unsigned char ownsRenderTarget;
};
} // namespace Renderer
