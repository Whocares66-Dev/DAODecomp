#include "Graphics/MaterialManager.h"  // verified class header (tools/adopt.py)
#include "TexManager/TextureManager.h"
#include <xmmintrin.h>
#include "Renderer/RenderContext.h"  // verified class header (tools/adopt.py)
#include "Renderer/ICameraInternal.h"  // verified class header (tools/adopt.py)

namespace Renderer {
void Destroy(void* obj);
}

class RenderObject {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16(int flags);
};

namespace Graphics {



class GraphicsDriver {
public:
    virtual ~GraphicsDriver();
    virtual void ToggleFullscreen();
    virtual void SetDisplayMode();
    virtual void CreateSwapChain();
    virtual void CreateDefaultSwapChain();
    virtual void DestroySwapChain();
    virtual void GetDisplaySettings();
    virtual void vfunction7();
    virtual void vfunction8();
    virtual void vfunction9();
    virtual void Present();
    virtual void Clear();
    virtual void SetClearColor();
    virtual void SetClearDepth();
    virtual void SetClearStencil();
    virtual void CreateViewport();
    virtual void DestroyViewport();
    virtual void SetScissorRect();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void IsInScene();
    virtual void CreateVertexStream();
    virtual void CreateIndexStream();
    virtual void DestroyStream();
    virtual void CreateIndexedBatch();
    virtual void CreateBatch();
    virtual void CreateBatchWithPrimitive();
    virtual void DestroyBatch();
    virtual void DrawBatch();
    virtual void DrawBatchRange();
    virtual void DrawBatchIndexedRange();
    virtual void CreateEffectFromMemory();
    virtual void CreatePixelShaderFromSource();
    virtual void CreatePixelShaderFromBytecode();
    virtual void CreateVertexShaderFromSource();
    virtual void CreateVertexShaderFromBytecode();
    virtual void DestroyShader();
    virtual void SetPixelShader();
    virtual void SetVertexShader();
    virtual void SetRenderState();
    virtual void SetSamplerStateUnchecked();
    virtual void SetSamplerState();
    virtual void GetMesh();
    virtual void CreateTexture2D();
    virtual void CreateTextureCubeMap();
    virtual void CreateVolumeTexture();
    virtual void CreateVolumeTextureFromMemory();
    virtual void SetTextureLoadSize();
    virtual void CreateTextureFromMemory();
    virtual void DestroyTexture();
    virtual void UpdateTexture();
    virtual void CopyBackBufferToSurface();
    virtual void CreateBackBufferRenderTarget();
    virtual void CreateTextureRenderTarget();
    virtual bool DestroyRenderTarget();
    virtual void UnbindRenderTarget(bool value);
    virtual void StretchRect();
    virtual void CreateFontGlyphBatch();
    virtual void DestroyFontGlyphBatch();
    virtual void PackColor();
    virtual void GetClearColor();
    virtual void LoadMeshFromXFile();
    virtual void GetDevice();
    virtual void vfFC();
    virtual void BindSwapSurface();
    virtual void PresentSurfaceRect(void *surface, int a, int b, int c, int d, int e);
    virtual void PresentSurface(void *surface);
};

}

extern Graphics::GraphicsDriver *g_graphics;

namespace Renderer {
class Renderer {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void PresentSurfaceRect(int a, int b, int c, int d, int e);
    int pad0[1];
    Graphics::GraphicsDriver* device;
    void* surface;
};
}

// The camera header has an independent vector declaration.

namespace SpeedTree {
void SetCameraAndLodFactor(void* camera);
}

namespace Renderer {
void __stdcall ApplyCamera(void* camera, void* viewState);
}

// From src/Rendering/0x004593D0_Renderer_Renderer_Destroy.cpp
// FUNCTION: 0x004593D0
void Renderer::Destroy(void* obj)
{
    if (obj != 0) {
        static_cast<RenderObject*>(obj)->vfn16(1);
    }
}

// From src/Rendering/0x00459460_Renderer_Renderer_PresentSurfaceRect.cpp
// FUNCTION: 0x00459460
void Renderer::Renderer::PresentSurfaceRect(int a, int b, int c, int d, int e)
{
    if (surface != 0) {
        device->PresentSurfaceRect(surface, a, b, c, d, e);
    }
    if (!g_graphics->DestroyRenderTarget()) {
        TexManager::TextureManager::Get()->ReloadTextures(true);
        Graphics::MaterialManager::Get()->ReloadShaders();
    }
}

// From src/Rendering/0x004597D0_Renderer_Renderer_ApplyCamera.cpp
// FUNCTION: 0x004597D0
void __stdcall Renderer::ApplyCamera(void* camera, void* viewState)
{
    ::Renderer::ICameraInternal* cam = (::Renderer::ICameraInternal*)camera;
    cam->ApplyViewport();
    SpeedTree::SetCameraAndLodFactor(camera);
    Math::Matrix4x4f buf;
    // MSVC returns GetProjectionMatrix through a hidden buffer and returns its address.
    typedef Math::Matrix4x4f* (__thiscall *ProjectionWithBuffer)(::Renderer::ICameraInternal*, Math::Matrix4x4f*);
    __m128* src = (__m128*)reinterpret_cast<ProjectionWithBuffer>((*reinterpret_cast<void***>(cam))[34])(cam, &buf);
    __m128* dst = (__m128*)viewState;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    ::Renderer::RenderContext* rc = (::Renderer::RenderContext*)viewState;
    void* matrix = cam->GetViewMatrix(buf.m);
    rc->SetViewMatrix(matrix);
    ((::Renderer::ICameraInternal*)viewState)->ICameraInternal::SetFloat13C(cam->GetFloat138());
}
