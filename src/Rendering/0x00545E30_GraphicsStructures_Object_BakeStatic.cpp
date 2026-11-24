#include <math.h>
#include <xmmintrin.h>
#include <intrin.h>

// ObjectNode.h carries private copies of Object, Quaternion, Vector3 and Matrix4x4f: kept apart from the real ones.
#define Object ObjectNodeOwnerView
#define Quaternion ObjectNodeQuaternion
#define Vector3 ObjectNodeVector3
#define Matrix4x4f ObjectNodeMatrix4x4f
#include "GraphicsStructures/ObjectNode.h"
#undef Matrix4x4f
#undef Vector3
#undef Quaternion
#undef Object
#include "GraphicsStructures/Object.h"

namespace Math {

namespace Matrix4x4f {
float* __cdecl MultiplyVector4(float* out, float* matrix, float* v);
void* __cdecl FromQuaternionTranslationScale(void* out, void* q, void* translation, void* scale);
}
}

// 64-byte matrix storage (4 rows), written by FromQuaternionTranslationScale.
struct Mat4Storage {
    Math::Vector4f r0;
    Math::Vector4f r1;
    Math::Vector4f r2;
    Math::Vector4f r3;
};

// FUNCTION: 0x00545E30
void GraphicsStructures::Object::BakeStatic()
{
    Mat4Storage mat;
    Math::Vector4f pos;
    Math::Vector4f sc;
    Math::Vector4f c;
    __declspec(align(16)) Math::Vector4f diff;
    float len;
    if (physicsObjects.size() == 0) {
        ClearFlagBits(0x40);
        placeChanged = true;
        transformsPending = true;
        UpdateTransforms(0);
        rootNode->BakeWorldPlacement();
        SetFlagBits(0x40);
        _mm_store_ps(&diff.x, _mm_sub_ps(_mm_load_ps(&boundsMax.x), _mm_load_ps(&boundsMin.x)));
        len = sqrtf((diff.y * diff.y + diff.x * diff.x) + diff.z * diff.z);
        pos.x = place.x;
        pos.y = place.y;
        pos.z = place.z;
        sc.x = scale;
        sc.y = scale;
        sc.z = scale;
        Math::Matrix4x4f::FromQuaternionTranslationScale(&mat, &orientation.x, &pos.x, &sc.x);
        c.x = (diff.x / 2.0) + boundsMin.x;
        c.y = (diff.y / 2.0) + boundsMin.y;
        c.z = (diff.z / 2.0) + boundsMin.z;
        c.w = 1.0f;
        float* r = Math::Matrix4x4f::MultiplyVector4(&diff.x, &mat.r0.x, &c.x);
        if (&boundingSphereCenter != (Math::Vector4f*)r) {
            boundingSphereCenter = *(Math::Vector4f*)r;
        }
        boundingSphereRadius = (float)(len * 0.5);
        SetFlagBits(0x20000);
    }
}
