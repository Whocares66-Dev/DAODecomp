#include "GraphicsStructures/Object.h"
#include "Math/Vector4f.h"
#include "Math/Matrix4x4f.h"

// FUNCTION: 0x00543010
void GraphicsStructures::Object::GetWorldBoundingBoxCorners(Math::Vector4f* c0, Math::Vector4f* c1, Math::Vector4f* c2, Math::Vector4f* c3, Math::Vector4f* c4, Math::Vector4f* c5, Math::Vector4f* c6, Math::Vector4f* c7)
{
    Math::Matrix4x4f mat;
    Math::Vector4f t(place.x, place.y, place.z);
    Math::Matrix4x4f::FromQuaternionTranslationScale(
        &mat,
        (const float*)&orientation,
        &t.x,
        (const float*)&Math::Vector4f(scale, scale, scale));

    Math::Vector4f v;
    v.x = boundsMax.x; v.y = boundsMin.y; v.z = boundsMax.z; v.w = 1.0f;
    *c1 = v;
    *c1 = *(Math::Vector4f*)Math::Matrix4x4f::MultiplyVector4(&v.x, (float*)&mat, (float*)c1);

    v.x = boundsMin.x; v.y = boundsMin.y; v.z = boundsMax.z; v.w = 1.0f;
    *c2 = v;
    *c2 = *(Math::Vector4f*)Math::Matrix4x4f::MultiplyVector4(&v.x, (float*)&mat, (float*)c2);

    v.x = boundsMin.x; v.y = boundsMax.y; v.z = boundsMax.z; v.w = 1.0f;
    *c3 = v;
    *c3 = *(Math::Vector4f*)Math::Matrix4x4f::MultiplyVector4(&v.x, (float*)&mat, (float*)c3);

    v.x = boundsMax.x; v.y = boundsMax.y; v.z = boundsMin.z; v.w = 1.0f;
    *c4 = v;
    *c4 = *(Math::Vector4f*)Math::Matrix4x4f::MultiplyVector4(&v.x, (float*)&mat, (float*)c4);

    v.x = boundsMax.x; v.y = boundsMin.y; v.z = boundsMin.z; v.w = 1.0f;
    *c5 = v;
    *c5 = *(Math::Vector4f*)Math::Matrix4x4f::MultiplyVector4(&v.x, (float*)&mat, (float*)c5);

    v.x = boundsMin.x; v.y = boundsMax.y; v.z = boundsMin.z; v.w = 1.0f;
    *c7 = v;
    *c7 = *(Math::Vector4f*)Math::Matrix4x4f::MultiplyVector4(&v.x, (float*)&mat, (float*)c7);

    Math::Vector4f tmp2;
    v.x = boundsMax.x; v.y = boundsMax.y; v.z = boundsMax.z; v.w = 1.0f;
    *c0 = *(Math::Vector4f*)Math::Matrix4x4f::MultiplyVector4(&tmp2.x, (float*)&mat, (float*)&v);
    v.x = boundsMin.x; v.y = boundsMin.y; v.z = boundsMin.z; v.w = 1.0f;
    *c6 = *(Math::Vector4f*)Math::Matrix4x4f::MultiplyVector4(&tmp2.x, (float*)&mat, (float*)&v);
}

