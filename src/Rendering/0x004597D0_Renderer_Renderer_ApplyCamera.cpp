#include <xmmintrin.h>
#include "Renderer/RenderContext.h"  // verified class header (tools/adopt.py)
// The camera header has an independent vector declaration.
#define Vector4f CameraVector4f
#include "Renderer/ICameraInternal.h"  // verified class header (tools/adopt.py)
#undef Vector4f

namespace SpeedTree {
void SetCameraAndLodFactor(void* camera);
}

namespace Renderer {
class Renderer {
public:
    static void __stdcall ApplyCamera(void* camera, void* viewState);
};
}

// FUNCTION: 0x004597D0
void __stdcall Renderer::Renderer::ApplyCamera(void* camera, void* viewState)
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






