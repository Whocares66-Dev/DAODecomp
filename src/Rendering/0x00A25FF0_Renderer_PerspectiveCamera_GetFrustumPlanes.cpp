// Candidate for 0x00A25FF0 Renderer::PerspectiveCamera::GetFrustumPlanes.

#include <Math/Plane.h>
#define _WINDOWS_
#include <Renderer/ICameraInternal.h>
#undef far

class __declspec(align(16)) Vector3 {
public:
    float x, y, z;
    static void Normalized(Vector3* out, const Vector3* v);
};

#include <xmmintrin.h>

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

namespace Renderer {
class PerspectiveCamera : public ICameraInternal {
public:
    
    void GetFrustumPlanes(void* planesOut);
};
}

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
