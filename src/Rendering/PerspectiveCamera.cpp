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
    float r;
    if (this->useDriverAspect != 0)
    {
        Graphics::GraphicsDriver *d = Graphics::GetCurrentDriver();
        r = d->GetAspectCorrection();
    }
    else
    {
        r = 1.0f;
    }
    return r;
}

// FUNCTION: 0x00A25AD0
void Renderer::PerspectiveCamera::BuildProjection()
{
    float ac = GetAspectCorrection();
    Math::Matrix4x4f::PerspectiveFovRH(&projection, fieldOfView, aspectRatio * ac, nearDistance, farDistance);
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
    Vector4f position, forward, right0, up0;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    forward.x = 0.0f;
    float *f = &forward.x;
    f[1] = 0.0f;
    f[2] = 0.0f;
    right0.x = -1.0f;
    right0.y = 0.0f;
    right0.z = 0.0f;
    right0.w = 0.0f;
    up0.x = 0.0f;
    up0.y = -1.0f;
    up0.z = 0.0f;
    up0.w = 0.0f;
    float half = (float)(fieldOfView * 0.5);
    float t = tan(half);
    GetPosition(&position.x);
    GetForward(&forward.x);
    Vector4f tmp;
    Vector4f right = transform(cameraToWorld, right0, tmp);
    Vector4f up = transform(cameraToWorld, up0, tmp);

    float h;
    h = (volatile float &)nearDistance * t;
    float w = (correction * (h * aspectRatio));
    Vector4f dx = scale(right, w);
    Vector4f dy = scale(up, h);
    Vector4f dx2 = scale(dx, 2.0);
    Vector4f dy2 = scale(dy, 2.0);

    out[0].simd = sub(sub(add(position, scale(forward, nearDistance)), dx), dy).v;
    _mm_store_ps(&out[1].x, _mm_add_ps(dx2.v, out[0].simd));
    __m128 corner = out[0].simd;
    corner = _mm_add_ps(corner, dy2.v);
    _mm_store_ps(&out[2].x, corner);
    _mm_store_ps(&out[3].x, _mm_add_ps(out[1].simd, dy2.v));

    h = t * farDistance;
    w = h * aspectRatio * correction;
    dx = scale(right, w);
    dy = scale(up, h);
    dx2 = scale(dx, 2.0);
    dy2 = scale(dy, 2.0);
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
    __declspec(align(16)) Vector3 n;
    n.x = 0.0f;
    n.y = 0.0f;
    n.z = 0.0f;
    Math::Plane *planes = planesOut;
    Math::Matrix4x4f vp;
    Math::Matrix4x4f::Multiply(&vp, &GetProjectionMatrix(), &GetViewMatrix());
    float *m = vp.m;

    n.x = (volatile float &)m[12] + m[0];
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

    Vector3 &fwd = n;
    GetForward(&fwd.x);
    __declspec(align(16)) Vector3 farNormal;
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
    planes[5].SetFromNormalDistance(&farNormal, -d, true);
}

// FUNCTION: 0x00A262D0
void Renderer::PerspectiveCamera::UnprojectScreenPoint(int x, int y, Math::Vector4f *nearPoint,
                                                       Math::Vector4f *farPoint)
{
    float aspect = GetAspectCorrection();
    float yf = (float)y;
    int h = viewport->GetHeight();
    float yt = yf / (float)h;
    float t1 = 1.0f - yt;
    float fy = (float)((t1 - 0.5) * 2.0);
    float xf = (float)x;
    int w = viewport->GetWidth();
    float xt = xf / (float)w;
    float fx = (float)((xt - 0.5) * 2.0);
    float nearD = (nearDistance == 0.0f) ? 0.1f : nearDistance;
    float farD = (farDistance != 0.0f) ? farDistance : 0.1f;
    float hf = (float)(fieldOfView * 0.5);
    float tn = (float)tan((double)hf);
    float halfHeight = nearD * tn;
    float nw = halfHeight * aspectRatio * aspect;

    nearPoint->x = nw * fx;
    nearPoint->y = halfHeight * fy;
    nearPoint->z = -nearD;
    hf = (float)(fieldOfView * 0.5);
    float tf = (float)tan((double)hf);
    halfHeight = farD * tf;
    float fw = halfHeight * aspectRatio * aspect;
    farPoint->x = fw * fx;
    farPoint->y = halfHeight * fy;
    farPoint->z = -farD;

    Math::Vector4f in;
    Math::Vector4f out;
    Math::Vector4f tmp;
    in.x = nearPoint->x;
    in.y = nearPoint->y;
    in.z = nearPoint->z;
    in.w = 1.0f;
    Math::Vector4f *result = Math::Matrix4x4f::MultiplyVector4(&out, cameraToWorld, in);
    tmp.x = result->x;
    tmp.y = result->y;
    tmp.z = result->z;
    tmp.w = result->w;
    tmp.NormalizeW();
    nearPoint->v = tmp.v;

    in.x = farPoint->x;
    in.y = farPoint->y;
    in.z = farPoint->z;
    in.w = 1.0f;
    result = Math::Matrix4x4f::MultiplyVector4(&out, cameraToWorld, in);
    tmp.x = result->x;
    tmp.y = result->y;
    tmp.z = result->z;
    tmp.w = result->w;
    tmp.NormalizeW();
    farPoint->v = tmp.v;
}
