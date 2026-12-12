#include "PCH/GraphicsPCH.h"
#include "Renderer/OrthogonalCamera.h"
#include "D3DDriver/D3DViewport.h"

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
    float fraction = static_cast<float>(x) / viewport->GetWidth();
    float nx = (1.0f - fraction) * left + right * fraction;
    fraction = static_cast<float>(y) / viewport->GetHeight();
    float ny = (1.0f - fraction) * top + bottom * fraction;
    nearOut->x = nx;
    farOut->x = nx;
    nearOut->y = ny;
    farOut->y = ny;
    nearOut->z = nearDistance;
    farOut->z = farDistance;

    Math::Vector4f result;
    {
        Math::Vector4f point(nearOut->x, nearOut->y, nearOut->z, 1.0f);
        Math::Vector4f world = *Math::Matrix4x4f::MultiplyVector4(&result, cameraToWorld, point);
        world.NormalizeW();
        nearOut->v = world.v;
    }
    {
        Math::Vector4f point(farOut->x, farOut->y, farOut->z, 1.0f);
        Math::Vector4f world = *Math::Matrix4x4f::MultiplyVector4(&result, cameraToWorld, point);
        world.NormalizeW();
        farOut->v = world.v;
    }
}

static inline float DotXYZ(const Math::Vector4f &normal, const Math::Vector4f &point)
{
    return normal.y * point.y + normal.x * point.x + normal.z * point.z;
}

static inline void ProjectPoint(Math::Vector4f &projected, const Math::Matrix4x4f &cameraToWorld, Math::Vector4f &axis,
                                Math::Vector4f &transformed)
{
    axis.w = 1.0f;
    const Math::Vector4f &result = *Math::Matrix4x4f::MultiplyVector4(&transformed, cameraToWorld, axis);
    projected.x = result.x;
    projected.y = result.y;
    projected.z = result.z;
    projected.w = result.w;
    projected.NormalizeW();
}

// From src/Rendering/0x00A254D0_Renderer_OrthogonalCamera_GetFrustumPlanes.cpp
// FUNCTION: 0x00A254D0
void Renderer::OrthogonalCamera::GetFrustumPlanes(Math::Plane *planes)
{
    Math::Vector4f normal;
    Math::Vector4f point;
    Quaternion rotation(0.0f, 0.0f, 0.0f, 1.0f);
    Math::Vector4f vectors[3];
    Math::Vector4f &projected = vectors[0];
    Math::Vector4f &axis = vectors[1];
    Math::Vector4f &transformed = vectors[2];

    const Vector3 *const direction = (const Vector3 *)&axis;
    cameraToWorld.ToQuaternion(&rotation.x, 1.0f);

    SetXYZ(projected, left, 0.0f, 0.0f);
    projected.w = 1.0f;
    Math::Vector4f *result = Math::Matrix4x4f::MultiplyVector4(&axis, cameraToWorld, projected);
    float inverseW = (result->w != 0.0f) ? 1.0f / result->w : 1.0f;
    point.x = result->x * inverseW;
    point.y = result->y * inverseW;
    point.z = result->z * inverseW;
    SetXYZ(axis, 1.0f, 0.0f, 0.0f);
    Quaternion::RotateVector(&normal, &rotation, direction);
    float distance = DotXYZ(normal, point);
    planes[0].SetFromNormalDistance(&normal, -distance, false);

    SetXYZ(axis, right, 0.0f, 0.0f);
    ProjectPoint(projected, cameraToWorld, axis, transformed);
    SetXYZ(axis, -1.0f, 0.0f, 0.0f);
    point.v = projected.v;
    normal.v = Quaternion::RotateVector(&transformed, &rotation, direction)->v;
    distance = DotXYZ(normal, point);
    planes[1].SetFromNormalDistance(&normal, -distance, false);

    projected.y = bottom;
    SetXYZ(axis, 0.0f, projected.y, 0.0f);
    ProjectPoint(projected, cameraToWorld, axis, transformed);
    SetXYZ(axis, 0.0f, -1.0f, 0.0f);
    point.v = projected.v;
    normal.v = Quaternion::RotateVector(&transformed, &rotation, direction)->v;
    planes[2].SetFromNormalDistance(&normal, DotXYZ(normal, point), false);

    projected.y = top;
    SetXYZ(axis, 0.0f, projected.y, 0.0f);
    ProjectPoint(projected, cameraToWorld, axis, transformed);
    SetXYZ(axis, 0.0f, 1.0f, 0.0f);
    point.v = projected.v;
    normal.v = Quaternion::RotateVector(&transformed, &rotation, direction)->v;
    planes[3].SetFromNormalDistance(&normal, DotXYZ(normal, point), false);

    projected.z = nearDistance;
    SetXYZ(axis, 0.0f, 0.0f, projected.z);
    ProjectPoint(projected, cameraToWorld, axis, transformed);
    SetXYZ(axis, 0.0f, 0.0f, -1.0f);
    point.v = projected.v;
    normal.v = Quaternion::RotateVector(&transformed, &rotation, direction)->v;
    distance = DotXYZ(normal, point);
    planes[4].SetFromNormalDistance(&normal, -distance, false);

    projected.z = farDistance;
    SetXYZ(axis, 0.0f, 0.0f, projected.z);
    ProjectPoint(projected, cameraToWorld, axis, transformed);
    SetXYZ(axis, 0.0f, 0.0f, 1.0f);
    point.v = projected.v;
    normal.v = Quaternion::RotateVector(&transformed, &rotation, direction)->v;
    distance = DotXYZ(normal, point);
    planes[5].SetFromNormalDistance(&normal, -distance, false);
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
