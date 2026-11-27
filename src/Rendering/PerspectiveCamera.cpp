#include "Renderer/PerspectiveCamera.h"
#include "Graphics/ICamera.h"
#include "Renderer/ICameraInternal.h"
#include <Math/Plane.h>
#include <Renderer/ICameraInternal.h>
#include <xmmintrin.h>
#include "EclipseGame.h"

#define _WINDOWS_

#undef far

namespace Graphics {
class IDriver {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
    virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();
    virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34();
    virtual void vf35(); virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44();
    virtual void vf45(); virtual void vf46(); virtual void vf47(); virtual void vf48(); virtual void vf49();
    virtual void vf50(); virtual void vf51(); virtual void vf52(); virtual void vf53(); virtual void vf54();
    virtual void vf55(); virtual void vf56(); virtual void vf57(); virtual void vf58(); virtual void vf59();
    virtual void vf60(); virtual void vf61(); virtual void vf62(); virtual void vf63(); virtual void vf64();
    virtual void vf65(); virtual void vf66(); virtual void vf67(); virtual void vf68(); virtual void vf69();
    virtual void vf70(); virtual void vf71(); virtual void vf72(); virtual void vf73(); virtual void vf74();
    virtual void vf75(); virtual void vf76(); virtual void vf77(); virtual void vf78(); virtual void vf79();
    virtual void vf80(); virtual void vf81(); virtual void vf82(); virtual void vf83(); virtual void vf84();
    virtual void vf85(); virtual void vf86(); virtual void vf87(); virtual void vf88(); virtual void vf89();
    virtual void vf90(); virtual void vf91(); virtual void vf92(); virtual void vf93(); virtual void vf94();
    virtual void vf95(); virtual void vf96();
    virtual float GetAspectCorrection();
};
}


namespace Graphics {
void* GetCurrentDriver();
}


class __declspec(align(16)) Vector3 {
public:
    float x, y, z;
    static void Normalized(Vector3* out, const Vector3* v);
};

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

#define slot3() SetFieldOfView(float)

#define slot17() UnprojectScreenPoint(int, int, Math::Vector4f*, Math::Vector4f*)

#define slot20() GetFrustumCorners(Math::Vector4f*)

#define slot21() GetFrustumPlanes(void*)

#undef slot3

#undef slot17

#undef slot20

#undef slot21

extern float g_defaultFieldOfView;

// From src/Rendering/0x00A259E0_Renderer_PerspectiveCamera_PerspectiveCamera.cpp
// FUNCTION: 0x00A259E0
Renderer::PerspectiveCamera::~PerspectiveCamera() {}

// FUNCTION: 0x00A259F0
float Renderer::PerspectiveCamera::GetFieldOfView()
{
    return fieldOfView;
}

// FUNCTION: 0x00A25A00
float Renderer::PerspectiveCamera::GetAspectRatio()
{
    return aspectRatio;
}

// From src/Rendering/0x00A25A10_Renderer_PerspectiveCamera_SetViewport.cpp
// FUNCTION: 0x00A25A10
void Renderer::PerspectiveCamera::SetViewport(int x, int y, int width, int height)
{
    if (width != 0 && height != 0) {
        ICameraInternal::SetViewport(x, y, width, height);
        this->projectionDirty = true;
        this->aspectRatio = (float)width / (float)height;
    }
}

// From src/Rendering/0x00A25A50_Renderer_PerspectiveCamera_SetFieldOfView.cpp
// FUNCTION: 0x00A25A50
void Renderer::PerspectiveCamera::SetFieldOfView(float fieldOfView)
{
    this->projectionDirty = true;
    this->fieldOfView = fieldOfView;
}

// From src/Rendering/0x00A25A70_Renderer_PerspectiveCamera_SetProjectionParameters.cpp
// FUNCTION: 0x00A25A70
void Renderer::PerspectiveCamera::SetProjectionParameters(float fieldOfView, float aspect, float nearDistance, float farDistance)
{
    this->projectionDirty = true;
    this->fieldOfView = fieldOfView;
    this->aspectRatio = aspect;
    this->nearDistance = nearDistance;
    this->farDistance = farDistance;
}

// From src/Rendering/0x00A25AA0_Renderer_PerspectiveCamera_GetAspectCorrection.cpp
// FUNCTION: 0x00A25AA0
float Renderer::PerspectiveCamera::GetAspectCorrection()
{
    float r;
    if (this->useDriverAspect != 0) {
        Graphics::IDriver* d = (Graphics::IDriver*)Graphics::GetCurrentDriver();
        r = d->GetAspectCorrection();
    } else {
        r = 1.0f;
    }
    return r;
}

// FUNCTION: 0x00A25B30
Renderer::PerspectiveCamera::PerspectiveCamera(const ECBase::ECString& name, bool applyAspectCorrection, int queueType)
    : ICameraInternal(name, queueType), fieldOfView(1.5707963705062866f)
{
    this->aspectRatio = 1.0f;
    if (EclipseGame::Get() != 0) {
        if (EclipseGame::Get()->f259 == 0) {
            this->useDriverAspect = applyAspectCorrection;
            return;
        }
    }
    this->useDriverAspect = 0;
}

// From src/Rendering/0x00A25FF0_Renderer_PerspectiveCamera_GetFrustumPlanes.cpp
// FUNCTION: 0x00A25FF0
void Renderer::PerspectiveCamera::GetFrustumPlanes(void* planesOut) {
    Vec4 pos;
    Vec4 off;
    float far;
    volatile float d;
    Vector3 n;
    n.x = 0.0f;
    n.y = 0.0f;
    n.z = 0.0f;
    Math::Plane* planes = (Math::Plane*)planesOut;
    Math::Matrix4x4f vp;
    Math::Matrix4x4f view;
    Math::Matrix4x4f proj;
    Math::Matrix4x4f::Multiply(&vp, &GetProjectionMatrix(), (Math::Matrix4x4f*)GetViewMatrix(view.m));
    float* m = vp.m;

    n.x = (volatile float&)m[12] + m[0];
    n.y = m[13] + m[1];
    n.z = m[14] + m[2];
    d = m[15] + m[3];
    planes[0].SetFromNormalDistance(&n, d, true);

    n.x = m[12] - m[0];
    n.y = m[13] - m[1];
    n.z = m[14] - m[2];
    d = m[15] - m[3];
    planes[1].SetFromNormalDistance(&n, d, true);

    n.x = m[12] - m[4];
    n.y = m[13] - m[5];
    n.z = m[14] - m[6];
    d = m[15] - m[7];
    planes[2].SetFromNormalDistance(&n, d, true);

    n.x = m[4] + m[12];
    n.y = m[5] + m[13];
    n.z = m[6] + m[14];
    d = m[7] + m[15];
    planes[3].SetFromNormalDistance(&n, d, true);

    n.x = m[8] + m[12];
    n.y = m[9] + m[13];
    n.z = m[10] + m[14];
    d = m[11] + m[15];
    planes[4].SetFromNormalDistance(&n, d, true);

    Vector3& fwd = n;
    GetForward(&fwd.x);
    Vector3 unusedN;
    Vector3::Normalized(&unusedN, &fwd);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    GetPosition(&pos.x);
    far = farDistance;
    off.x = fwd.x * far;
    off.y = fwd.y * far;
    off.z = fwd.z * far;

    *(__m128*)&pos = _mm_add_ps(*(__m128*)&pos, *(__m128*)&off);
    // Far plane normal
    const float normalX = -fwd.x;
    off.x = normalX;
    const float normalY = -fwd.y;
    off.y = normalY;
    const float normalZ = -fwd.z;
    off.z = normalZ;
    unusedN.x = normalX;
    unusedN.y = normalY;
    unusedN.z = normalZ;
    d = ((const volatile Vec4&)off).x * pos.x + ((const volatile Vec4&)off).y * pos.y + ((const volatile Vec4&)off).z * pos.z;
    planes[5].SetFromNormalDistance(&unusedN, -d, true);
}
