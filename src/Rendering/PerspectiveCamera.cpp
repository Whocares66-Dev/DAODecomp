#include "PCH/GraphicsPCH.h"
#include "Renderer/PerspectiveCamera.h"
#include "Graphics/ICamera.h"
#include "Renderer/ICameraInternal.h"
#include "D3DDriver/D3DViewport.h"
#include "Math/Vector3f.h"
#include <Math/Plane.h>
#include <xmmintrin.h>
#include "EclipseGame.h"

#include "Graphics.h"
#include "Graphics/GraphicsDriver.h"
#include "Math/Vector3.h"
#include <math.h>

#undef far

// From
// src/Rendering/0x00A259E0_Renderer_PerspectiveCamera_PerspectiveCamera.cpp
// FUNCTION: 0x00A259E0
Renderer::PerspectiveCamera::~PerspectiveCamera()
{
}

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
    if (width != 0 && height != 0)
    {
        ICameraInternal::SetViewport(x, y, width, height);
        this->projectionDirty = true;
        this->aspectRatio = static_cast<float>(width) / height;
    }
}

// From src/Rendering/0x00A25A50_Renderer_PerspectiveCamera_SetFieldOfView.cpp
// FUNCTION: 0x00A25A50
void Renderer::PerspectiveCamera::SetFieldOfView(float fieldOfView)
{
    this->projectionDirty = true;
    this->fieldOfView = fieldOfView;
}

// From
// src/Rendering/0x00A25A70_Renderer_PerspectiveCamera_SetProjectionParameters.cpp
// FUNCTION: 0x00A25A70
void Renderer::PerspectiveCamera::SetProjectionParameters(float fieldOfView, float aspect, float nearDistance,
                                                          float farDistance)
{
    this->projectionDirty = true;
    this->fieldOfView = fieldOfView;
    this->aspectRatio = aspect;
    this->nearDistance = nearDistance;
    this->farDistance = farDistance;
}

// From
// src/Rendering/0x00A25AA0_Renderer_PerspectiveCamera_GetAspectCorrection.cpp
// FUNCTION: 0x00A25AA0
float Renderer::PerspectiveCamera::GetAspectCorrection()
{
    float correction;
    if (this->useDriverAspect != 0)
    {
        correction = Graphics::GetCurrentDriver()->GetAspectCorrection();
    }
    else
    {
        correction = 1.0f;
    }
    return correction;
}

// FUNCTION: 0x00A25AD0
void Renderer::PerspectiveCamera::BuildProjection()
{
    float correction = GetAspectCorrection();
    Math::Matrix4x4f::PerspectiveFovRH(&projection, fieldOfView, aspectRatio * correction, nearDistance, farDistance);
    projectionDirty = false;
}

// FUNCTION: 0x00A25B30
Renderer::PerspectiveCamera::PerspectiveCamera(const ECBase::ECString &name, bool applyAspectCorrection, int queueType)
    : ICameraInternal(name, queueType), fieldOfView(1.5707963705062866f)
{
    this->aspectRatio = 1.0f;
    if (GetEclipseGame() != 0)
    {
        if (GetEclipseGame()->f259 == 0)
        {
            this->useDriverAspect = applyAspectCorrection;
            return;
        }
    }
    this->useDriverAspect = 0;
}

using Math::Vector4f;
inline Vector4f scale(const Vector4f &v, float s)
{
    Vector4f r, t;
    double x = v.x * (double)s;
    double y = v.y * (double)s;
    double z = v.z * (double)s;
    t.x = (float)x;
    t.y = (float)y;
    t.z = (float)z;
    r.v = t.v;
    return r;
}

inline Vector4f add(const Vector4f &a, const Vector4f &b)
{
    Vector4f r;
    r.v = _mm_add_ps(a.v, b.v);
    return r;
}

inline Vector4f sub(const Vector4f &a, const Vector4f &b)
{
    Vector4f r;
    r.v = _mm_sub_ps(a.v, b.v);
    return r;
}

__forceinline Vector4f transform(Math::Matrix4x4f &m, Vector4f &v, Vector4f &tmp)
{
    Vector4f r;
    Math::Vector4f *p = Math::Matrix4x4f::MultiplyVector4(&tmp, m, v);
    float inv = p->w != 0.0f ? 1.0f / p->w : 1.0f;
    float x = p->x, y = p->y, z = p->z;
    r.x = inv * x;
    r.y = inv * y;
    r.z = inv * z;
    return r;
}

// FUNCTION: 0x00A25C00
void Renderer::PerspectiveCamera::GetFrustumCorners(Vector3f *out)
{
    float correction = GetAspectCorrection();
    Vector4f position, forward, rightAxis, upAxis;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    forward.x = 0.0f;
    float *forwardComponents = &forward.x;
    forwardComponents[1] = 0.0f;
    forwardComponents[2] = 0.0f;
    rightAxis.x = -1.0f;
    rightAxis.y = 0.0f;
    rightAxis.z = 0.0f;
    rightAxis.w = 0.0f;
    upAxis.x = 0.0f;
    upAxis.y = -1.0f;
    upAxis.z = 0.0f;
    upAxis.w = 0.0f;
    float halfFov = fieldOfView * 0.5f;
    float tangent = tan(halfFov);
    GetPosition(&position.x);
    GetForward(&forward.x);
    Vector4f transformed;
    Vector4f right = transform(cameraToWorld, rightAxis, transformed);
    Vector4f up = transform(cameraToWorld, upAxis, transformed);

    float halfHeight = nearDistance * tangent;
    float halfWidth = halfHeight * aspectRatio * correction;
    Vector4f dx = scale(right, halfWidth);
    Vector4f dy = scale(up, halfHeight);
    Vector4f dx2 = scale(dx, 2.0f);
    Vector4f dy2 = scale(dy, 2.0f);

    out[0].simd = sub(sub(add(position, scale(forward, nearDistance)), dx), dy).v;
    _mm_store_ps(&out[1].x, _mm_add_ps(dx2.v, out[0].simd));
    __m128 corner = out[0].simd;
    corner = _mm_add_ps(corner, dy2.v);
    _mm_store_ps(&out[2].x, corner);
    _mm_store_ps(&out[3].x, _mm_add_ps(out[1].simd, dy2.v));

    halfHeight = tangent * farDistance;
    halfWidth = halfHeight * aspectRatio * correction;
    dx = scale(right, halfWidth);
    dy = scale(up, halfHeight);
    dx2 = scale(dx, 2.0f);
    dy2 = scale(dy, 2.0f);
    _mm_store_ps(&out[4].x, sub(sub(add(scale(forward, farDistance), position), dx), dy).v);
    _mm_store_ps(&out[5].x, _mm_add_ps(dx2.v, out[4].simd));
    _mm_store_ps(&out[6].x, _mm_add_ps(dy2.v, out[4].simd));
    _mm_store_ps(&out[7].x, _mm_add_ps(dy2.v, out[5].simd));
}

// From src/Rendering/0x00A25FF0_Renderer_PerspectiveCamera_GetFrustumPlanes.cpp
// FUNCTION: 0x00A25FF0
void Renderer::PerspectiveCamera::GetFrustumPlanes(Math::Plane *planesOut)
{
    Math::Vector4f pos;
    Math::Vector4f off;
    float far;
    float d;
    Math::Vector4f n(0.0f, 0.0f, 0.0f);
    Math::Plane *planes = planesOut;
    Math::Matrix4x4f vp;
    Math::Matrix4x4f::Multiply(&vp, &GetProjectionMatrix(), &GetViewMatrix());
    float *m = vp.m;

    n.x = (volatile float &)m[12] + m[0];
    n.y = m[13] + m[1];
    n.z = m[14] + m[2];
    d = m[15] + m[3];
    planes[0].SetFromNormalDistance(&n.v, d, true);

    n.x = m[12] - m[0];
    n.y = m[13] - m[1];
    n.z = m[14] - m[2];
    d = m[15] - m[3];
    planes[1].SetFromNormalDistance(&n.v, d, true);

    n.x = m[12] - m[4];
    n.y = m[13] - m[5];
    n.z = m[14] - m[6];
    d = m[15] - m[7];
    planes[2].SetFromNormalDistance(&n.v, d, true);

    n.x = m[4] + m[12];
    n.y = m[5] + m[13];
    n.z = m[6] + m[14];
    d = m[7] + m[15];
    planes[3].SetFromNormalDistance(&n.v, d, true);

    n.x = m[8] + m[12];
    n.y = m[9] + m[13];
    n.z = m[10] + m[14];
    d = m[11] + m[15];
    planes[4].SetFromNormalDistance(&n.v, d, true);

    Math::Vector4f &fwd = n;
    GetForward(&fwd.x);
    Math::Vector4f farNormal;
    Vector3::Normalized(&farNormal, &fwd);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    GetPosition(&pos.x);
    far = farDistance;
    off.x = fwd.x * far;
    off.y = fwd.y * far;
    off.z = fwd.z * far;

    pos.v = _mm_add_ps(pos.v, off.v);
    // Far plane normal
    const float normalX = -fwd.x;
    off.x = normalX;
    const float normalY = -fwd.y;
    off.y = normalY;
    const float normalZ = -fwd.z;
    off.z = normalZ;
    farNormal.x = normalX;
    farNormal.y = normalY;
    farNormal.z = normalZ;
    d = ((const volatile Math::Vector4f &)off).x * pos.x + ((const volatile Math::Vector4f &)off).y * pos.y +
        ((const volatile Math::Vector4f &)off).z * pos.z;
    planes[5].SetFromNormalDistance(&farNormal.v, -d, true);
}

// FUNCTION: 0x00A262D0
void Renderer::PerspectiveCamera::UnprojectScreenPoint(int x, int y, Math::Vector4f *nearPoint,
                                                       Math::Vector4f *farPoint)
{
    float correction = GetAspectCorrection();
    float pixelY = y;
    int height = viewport->GetHeight();
    float fractionY = pixelY / height;
    float invertedY = 1.0f - fractionY;
    float normalizedY = (invertedY - 0.5f) * 2.0f;
    float pixelX = x;
    int width = viewport->GetWidth();
    float fractionX = pixelX / width;
    float normalizedX = (fractionX - 0.5f) * 2.0f;
    float nearDepth = (nearDistance == 0.0f) ? 0.1f : nearDistance;
    float farDepth = (farDistance != 0.0f) ? farDistance : 0.1f;
    float halfFov = fieldOfView * 0.5f;
    float halfHeight = nearDepth * tan(halfFov);
    float nearHalfWidth = halfHeight * aspectRatio * correction;

    nearPoint->x = nearHalfWidth * normalizedX;
    nearPoint->y = halfHeight * normalizedY;
    nearPoint->z = -nearDepth;

    halfFov = fieldOfView * 0.5f;
    halfHeight = farDepth * tan(halfFov);
    float farHalfWidth = halfHeight * aspectRatio * correction;
    farPoint->x = farHalfWidth * normalizedX;
    farPoint->y = halfHeight * normalizedY;
    farPoint->z = -farDepth;

    Math::Vector4f result;
    {
        Math::Vector4f point(nearPoint->x, nearPoint->y, nearPoint->z, 1.0f);
        Math::Vector4f world = *Math::Matrix4x4f::MultiplyVector4(&result, cameraToWorld, point);
        world.NormalizeW();
        nearPoint->v = world.v;
    }
    {
        Math::Vector4f point(farPoint->x, farPoint->y, farPoint->z, 1.0f);
        Math::Vector4f world = *Math::Matrix4x4f::MultiplyVector4(&result, cameraToWorld, point);
        world.NormalizeW();
        farPoint->v = world.v;
    }
}
