#include <xmmintrin.h>
namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
    Vector4f* NormalizeW();
};
class Matrix4x4f {
public:
    void ToQuaternion(void* out, float w);
    static float* __cdecl MultiplyVector4(float* out, float* matrix, float* v);
    float m[16];
};
class Plane {
public:
    int pad[8];
    void SetFromNormalDistance(const void* normal, float d, bool normalise);
};
}

struct __declspec(align(16)) Quaternion {
    float x, y, z, w;
    static Math::Vector4f* __cdecl RotateVector(Math::Vector4f* out, Quaternion* q, float* v);
};

namespace Graphics {
class ICamera {
public:
    virtual ~ICamera();
};
}

namespace Renderer {
class ICameraInternal : public Graphics::ICamera {
public:
    virtual ~ICameraInternal();
    int pad0[(0xc0 - 4) / 4];
    Math::Matrix4x4f cameraToWorld;
    int pad1[(0x130 - 0x100) / 4];
    float nearDistance;
    float farDistance;
    int unk138;
};

class OrthogonalCamera : public Renderer::ICameraInternal {
public:
    virtual ~OrthogonalCamera();
    void GetFrustumPlanes(void* planesOut);
    int pad2[(0x140 - 0x13c) / 4];
    float left;
    float right;
    float bottom;
    float top;
};
}

#define COPY(d, s) (*(__m128*)&(d) = *(__m128*)(s))

// FUNCTION: 0x00A254D0
void Renderer::OrthogonalCamera::GetFrustumPlanes(void* planesOut) {
    Math::Plane* planes = (Math::Plane*)planesOut;
    struct Frame {
        Math::Vector4f n;
        Math::Vector4f p;
        Quaternion q;
        Math::Vector4f vec;
        Math::Vector4f v;
        Math::Vector4f outv;
    } L;
    Math::Vector4f& n = L.n;
    Math::Vector4f& p = L.p;
    Quaternion& q = L.q;
    Math::Vector4f& vec = L.vec;
    Math::Vector4f& v = L.v;
    Math::Vector4f& outv = L.outv;
    float* r;
    float d;

    q.x = 0.0f; q.y = 0.0f; q.z = 0.0f; q.w = 1.0f;
    cameraToWorld.ToQuaternion(&q, 1.0f);

    vec.x = left; vec.y = 0.0f; vec.z = 0.0f; vec.w = 1.0f;
    r = Math::Matrix4x4f::MultiplyVector4(&v.x, (float*)&cameraToWorld, &vec.x);
    float inv = (r[3] != 0.0f) ? 1.0f / r[3] : 1.0f;
    p.x = (volatile float&)r[0] * inv; p.y = r[1] * inv; p.z = r[2] * inv;
    v.x = 1.0f; v.y = 0.0f; v.z = 0.0f;
    Quaternion::RotateVector(&n, &q, &v.x);
    d = n.y * p.y + n.x * p.x + n.z * p.z;
    planes[0].SetFromNormalDistance(&n, -d, false);

    v.x = right; v.y = 0.0f; v.z = 0.0f; v.w = 1.0f;
    r = Math::Matrix4x4f::MultiplyVector4(&outv.x, (float*)&cameraToWorld, &v.x);
    vec.x = r[0]; vec.y = r[1]; vec.z = r[2]; vec.w = r[3];
    vec.NormalizeW();
    v.x = -1.0f; v.y = 0.0f; v.z = 0.0f;
    COPY(p, &vec);
    COPY(n, Quaternion::RotateVector(&outv, &q, &v.x));
    d = n.y * p.y + n.x * p.x + n.z * p.z;
    planes[1].SetFromNormalDistance(&n, -d, false);

    vec.y = bottom;
    v.x = 0.0f; v.y = vec.y; v.z = 0.0f; v.w = 1.0f;
    r = Math::Matrix4x4f::MultiplyVector4(&outv.x, (float*)&cameraToWorld, &v.x);
    vec.x = r[0]; vec.y = r[1]; vec.z = r[2]; vec.w = r[3];
    vec.NormalizeW();
    v.x = 0.0f; v.y = -1.0f; v.z = 0.0f;
    COPY(p, &vec);
    COPY(n, Quaternion::RotateVector(&outv, &q, &v.x));
    planes[2].SetFromNormalDistance(&n, n.y * p.y + n.x * p.x + n.z * p.z, false);

    vec.y = top;
    v.x = 0.0f; v.y = vec.y; v.z = 0.0f; v.w = 1.0f;
    r = Math::Matrix4x4f::MultiplyVector4(&outv.x, (float*)&cameraToWorld, &v.x);
    vec.x = r[0]; vec.y = r[1]; vec.z = r[2]; vec.w = r[3];
    vec.NormalizeW();
    v.x = 0.0f; v.y = 1.0f; v.z = 0.0f;
    COPY(p, &vec);
    COPY(n, Quaternion::RotateVector(&outv, &q, &v.x));
    planes[3].SetFromNormalDistance(&n, n.y * p.y + n.x * p.x + n.z * p.z, false);

    vec.z = nearDistance;
    v.x = 0.0f; v.y = 0.0f; v.z = vec.z; v.w = 1.0f;
    r = Math::Matrix4x4f::MultiplyVector4(&outv.x, (float*)&cameraToWorld, &v.x);
    vec.x = r[0]; vec.y = r[1]; vec.z = r[2]; vec.w = r[3];
    vec.NormalizeW();
    v.x = 0.0f; v.y = 0.0f; v.z = -1.0f;
    COPY(p, &vec);
    COPY(n, Quaternion::RotateVector(&outv, &q, &v.x));
    d = n.y * p.y + n.x * p.x + n.z * p.z;
    planes[4].SetFromNormalDistance(&n, -d, false);

    vec.z = farDistance;
    v.x = 0.0f; v.y = 0.0f; v.z = vec.z; v.w = 1.0f;
    r = Math::Matrix4x4f::MultiplyVector4(&outv.x, (float*)&cameraToWorld, &v.x);
    vec.x = r[0]; vec.y = r[1]; vec.z = r[2]; vec.w = r[3];
    vec.NormalizeW();
    v.x = 0.0f; v.y = 0.0f; v.z = 1.0f;
    COPY(p, &vec);
    COPY(n, Quaternion::RotateVector(&outv, &q, &v.x));
    d = n.y * p.y + n.x * p.x + n.z * p.z;
    planes[5].SetFromNormalDistance(&n, -d, false);
}
