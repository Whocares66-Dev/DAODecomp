#include "PCH/GraphicsPCH.h"
#include "Renderer/OrthogonalCamera.h"

// From src/Rendering/0x00A25240_Renderer_OrthogonalCamera_OrthogonalCamera.cpp
// FUNCTION: 0x00A25240
Renderer::OrthogonalCamera::OrthogonalCamera(const ECBase::ECString &name, int queueType)
    : ICameraInternal(name, queueType)
{
    left = 0.0f;
    right = 0.0f;
    bottom = 0.0f;
    top = 0.0f;
}

// From src/Rendering/0x00A25280_Renderer_OrthogonalCamera_OrthogonalCamera.cpp
// FUNCTION: 0x00A25280
Renderer::OrthogonalCamera::~OrthogonalCamera()
{
}

// From src/Rendering/0x00A25290_Renderer_OrthogonalCamera_BuildProjection.cpp
// FUNCTION: 0x00A25290
void Renderer::OrthogonalCamera::BuildProjection()
{
    Math::Matrix4x4f::OrthoOffCenterLH(projection.m, left, right, bottom, top, nearDistance, farDistance);
}

// From src/Rendering/0x00A252E0_Renderer_OrthogonalCamera_SetBounds.cpp
// FUNCTION: 0x00A252E0
void Renderer::OrthogonalCamera::SetBounds(float left, float right, float bottom, float top, float nearDistance,
                                           float farDistance)
{
    projectionDirty = true;
    this->left = left;
    this->right = right;
    this->bottom = bottom;
    this->top = top;
    ICameraInternal::nearDistance = nearDistance;
    ICameraInternal::farDistance = farDistance;
}

// From
// src/Rendering/0x00A25350_Renderer_OrthogonalCamera_UnprojectScreenPoint.cpp
// FUNCTION: 0x00A25350
void Renderer::OrthogonalCamera::UnprojectScreenPoint(int x, int y, Math::Vector4f *nearOut, Math::Vector4f *farOut)
{
    float *nearPoint = (float *)nearOut;
    float *farPoint = (float *)farOut;
    float fxn = (float)x;
    float f = fxn / (float)viewport->GetWidth();
    float nx = (1.0f - f) * left + right * f;
    float fyn = (float)y;
    f = fyn / (float)viewport->GetHeight();
    float ny = (1.0f - f) * top + bottom * f;
    *nearPoint = nx;
    *farPoint = nx;
    nearPoint[1] = ny;
    farPoint[1] = ny;
    nearPoint[2] = nearDistance;
    farPoint[2] = farDistance;

    Math::Vector4f in;
    Math::Vector4f big;
    Math::Vector4f out;
    in.x = nearPoint[0];
    in.y = nearPoint[1];
    in.z = nearPoint[2];
    in.w = 1.0f;
    float *r = Math::Matrix4x4f::MultiplyVector4((float *)&big, cameraToWorld.m, (float *)&in);
    out.x = r[0];
    out.y = r[1];
    out.z = r[2];
    out.w = r[3];
    out.NormalizeW();
    *(__m128 *)nearPoint = *(__m128 *)&out;

    in.x = farPoint[0];
    in.y = farPoint[1];
    in.z = farPoint[2];
    in.w = 1.0f;
    r = Math::Matrix4x4f::MultiplyVector4((float *)&big, cameraToWorld.m, (float *)&in);
    out.x = r[0];
    out.y = r[1];
    out.z = r[2];
    out.w = r[3];
    out.NormalizeW();
    *(__m128 *)farPoint = *(__m128 *)&out;
}

// From src/Rendering/0x00A254D0_Renderer_OrthogonalCamera_GetFrustumPlanes.cpp
// FUNCTION: 0x00A254D0
void Renderer::OrthogonalCamera::GetFrustumPlanes(void *planesOut)
{
    Math::Plane *planes = (Math::Plane *)planesOut;
    struct Frame
    {
        Math::Vector4f n;
        Math::Vector4f p;
        Quaternion q;
        Math::Vector4f vec;
        Math::Vector4f v;
        Math::Vector4f outv;
    } L;
    Math::Vector4f &n = L.n;
    Math::Vector4f &p = L.p;
    Quaternion &q = L.q;
    Math::Vector4f &vec = L.vec;
    Math::Vector4f &v = L.v;
    Math::Vector4f &outv = L.outv;
    float *r;
    float d;

    q.x = 0.0f;
    q.y = 0.0f;
    q.z = 0.0f;
    q.w = 1.0f;
    cameraToWorld.ToQuaternion((float *)&q, 1.0f);

    vec.x = left;
    vec.y = 0.0f;
    vec.z = 0.0f;
    vec.w = 1.0f;
    r = Math::Matrix4x4f::MultiplyVector4(&v.x, (float *)&cameraToWorld, &vec.x);
    float inv = (r[3] != 0.0f) ? 1.0f / r[3] : 1.0f;
    p.x = (volatile float &)r[0] * inv;
    p.y = r[1] * inv;
    p.z = r[2] * inv;
    v.x = 1.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    Quaternion::RotateVector((Vector3 *)&n, &q, (const Vector3 *)&v.x);
    d = n.y * p.y + n.x * p.x + n.z * p.z;
    planes[0].SetFromNormalDistance(&n, -d, false);

    v.x = right;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 1.0f;
    r = Math::Matrix4x4f::MultiplyVector4(&outv.x, (float *)&cameraToWorld, &v.x);
    vec.x = r[0];
    vec.y = r[1];
    vec.z = r[2];
    vec.w = r[3];
    vec.NormalizeW();
    v.x = -1.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    COPY(p, &vec);
    COPY(n, Quaternion::RotateVector((Vector3 *)&outv, &q, (const Vector3 *)&v.x));
    d = n.y * p.y + n.x * p.x + n.z * p.z;
    planes[1].SetFromNormalDistance(&n, -d, false);

    vec.y = bottom;
    v.x = 0.0f;
    v.y = vec.y;
    v.z = 0.0f;
    v.w = 1.0f;
    r = Math::Matrix4x4f::MultiplyVector4(&outv.x, (float *)&cameraToWorld, &v.x);
    vec.x = r[0];
    vec.y = r[1];
    vec.z = r[2];
    vec.w = r[3];
    vec.NormalizeW();
    v.x = 0.0f;
    v.y = -1.0f;
    v.z = 0.0f;
    COPY(p, &vec);
    COPY(n, Quaternion::RotateVector((Vector3 *)&outv, &q, (const Vector3 *)&v.x));
    planes[2].SetFromNormalDistance(&n, n.y * p.y + n.x * p.x + n.z * p.z, false);

    vec.y = top;
    v.x = 0.0f;
    v.y = vec.y;
    v.z = 0.0f;
    v.w = 1.0f;
    r = Math::Matrix4x4f::MultiplyVector4(&outv.x, (float *)&cameraToWorld, &v.x);
    vec.x = r[0];
    vec.y = r[1];
    vec.z = r[2];
    vec.w = r[3];
    vec.NormalizeW();
    v.x = 0.0f;
    v.y = 1.0f;
    v.z = 0.0f;
    COPY(p, &vec);
    COPY(n, Quaternion::RotateVector((Vector3 *)&outv, &q, (const Vector3 *)&v.x));
    planes[3].SetFromNormalDistance(&n, n.y * p.y + n.x * p.x + n.z * p.z, false);

    vec.z = nearDistance;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = vec.z;
    v.w = 1.0f;
    r = Math::Matrix4x4f::MultiplyVector4(&outv.x, (float *)&cameraToWorld, &v.x);
    vec.x = r[0];
    vec.y = r[1];
    vec.z = r[2];
    vec.w = r[3];
    vec.NormalizeW();
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = -1.0f;
    COPY(p, &vec);
    COPY(n, Quaternion::RotateVector((Vector3 *)&outv, &q, (const Vector3 *)&v.x));
    d = n.y * p.y + n.x * p.x + n.z * p.z;
    planes[4].SetFromNormalDistance(&n, -d, false);

    vec.z = farDistance;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = vec.z;
    v.w = 1.0f;
    r = Math::Matrix4x4f::MultiplyVector4(&outv.x, (float *)&cameraToWorld, &v.x);
    vec.x = r[0];
    vec.y = r[1];
    vec.z = r[2];
    vec.w = r[3];
    vec.NormalizeW();
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 1.0f;
    COPY(p, &vec);
    COPY(n, Quaternion::RotateVector((Vector3 *)&outv, &q, (const Vector3 *)&v.x));
    d = n.y * p.y + n.x * p.x + n.z * p.z;
    planes[5].SetFromNormalDistance(&n, -d, false);
}

// the exe folds this trivial body with Stub::ReturnZeroFloat (0x0083A430)
float Renderer::OrthogonalCamera::GetFieldOfView()
{
    return 0.0f;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Renderer::OrthogonalCamera::GetFrustumCorners(Math::Vector4f *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Renderer::OrthogonalCamera::SetFieldOfView(float)
{
}
