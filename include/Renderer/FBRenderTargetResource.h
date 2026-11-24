#pragma once
#include "Renderer/FrameBufferResource.h"
#include "Renderer/IFBGenericSurfaceResource.h"
#pragma auto_inline(off)

#include "Multithreading/SynchSafePointer.h"

struct Vec4Field {
    Vec4Field() {
        color.r = 0.0f;
        color.g = 0.0f;
        color.b = 0.0f;
        color.a = 0.0f;
    }
    Renderer::ClearColor color;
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

class FBRenderTargetResource : public IFBGenericSurfaceResource {
public:
    FBRenderTargetResource(const std::basic_string<wchar_t>&);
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

    __forceinline std::basic_string<wchar_t>& GetName() { return name; }
    __forceinline void AssignTarget(TexManager::TextureManager* tm,
        const std::basic_string<wchar_t>& n, unsigned char fB, unsigned char fA) {
        int mode = unk3C;
        int height = unk30;
        int width = unk2C;
        sync58 = tm->CreateRenderTarget(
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
