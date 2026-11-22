#include "Math/Plane.h"

struct __declspec(align(16)) Vector3 {
    union {
        __m128 m;
        struct { float x, y, z; };
    };

    __forceinline Vector3() {}
    __forceinline Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
    __forceinline Vector3(__m128 a) : m(a) {}
    __forceinline Vector3& operator = (const Vector3& o) { m = o.m; return *this; }
    __forceinline Vector3 operator + (const Vector3& o) const { return Vector3(_mm_add_ps(m, o.m)); }
    __forceinline Vector3 operator - (const Vector3& o) const { return Vector3(_mm_sub_ps(m, o.m)); }
    __forceinline Vector3 operator * (const float& s) const { return Vector3(x * s, y * s, z * s); }
    __forceinline Vector3 ScaledDirection(const float& distance) const {
        float dx = x;
        float scale = distance;
        return Vector3(dx * scale, y * scale, z * scale);
    }
    __forceinline Vector3 operator - () const { return Vector3(-x, -y, -z); }
    __forceinline Vector3 Cross(const Vector3& o) const { return Vector3(y * o.z - z * o.y,
                       z * o.x - x * o.z,
                       x * o.y - y * o.x); }
    __forceinline float Dot(const Vector3& o) const { return x * o.x + y * o.y + z * o.z; }
    static Vector3 Normalized(const Vector3& v);
};

namespace Renderer {
class ICameraInternal {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual float GetAspectRatio();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void GetForward(Vector3* out);
    virtual void v12();
    virtual void GetRight(Vector3* out);
    virtual void GetPosition(Vector3* out);
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual float GetFieldOfView();
};

namespace ShadowMaps {
class Partition {
public:
    void BuildFrustum(ICameraInternal* camera, float* value);

private:
    int pad0[0xc0 / 4];
    float sliceStart;
    float sliceEnd;
    int pad1[2];
    Vector3 sliceCorners[8];
    Math::Plane endPlane;
    int pad2[(0x690 - 0x150 - 0x20) / 4];
    Vector3 sliceCenter;
};
}
}

// FUNCTION: 0x00451DB0
void Renderer::ShadowMaps::Partition::BuildFrustum(ICameraInternal* camera, float* value)
{
    Vector3 pos(0.0f, 0.0f, 0.0f);
    Vector3 up;
    Vector3 fwd(0.0f, 0.0f, 0.0f);
    Vector3 right(0.0f, 0.0f, 0.0f);

    float aspect = camera->GetAspectRatio();
    float halfTan = (float)tan((double)(float)(camera->GetFieldOfView() * 0.5));
    float nearHeight, nearWidth, farHeight, farWidth;
    nearHeight = halfTan * sliceStart;
    nearWidth = aspect * nearHeight;
    farHeight = halfTan * sliceEnd;
    farWidth = aspect * farHeight;

    camera->GetPosition(&pos);
    camera->GetForward(&fwd);
    camera->GetRight(&right);
    up = right.Cross(fwd);

    Vector3 nearCenter = pos + fwd.ScaledDirection(sliceStart);
    sliceCorners[0] = nearCenter + up * nearHeight - right * nearWidth;
    sliceCorners[1] = nearCenter + up * nearHeight + right * nearWidth;
    sliceCorners[2] = nearCenter - up * nearHeight + right * nearWidth;
    sliceCorners[3] = nearCenter - up * nearHeight - right * nearWidth;

    float farDistance = sliceEnd;
    Vector3 farCenter = pos + fwd * farDistance;
    sliceCorners[4] = farCenter + up * farHeight - right * farWidth;
    sliceCorners[5] = farCenter + up * farHeight + right * farWidth;
    sliceCorners[6] = farCenter - up * farHeight + right * farWidth;
    sliceCorners[7] = farCenter - up * farHeight - right * farWidth;

    Vector3 neg = -Vector3::Normalized(fwd);
    endPlane.SetFromNormalDistance(&neg, -farCenter.Dot(neg), true);

    float mid = (sliceEnd - sliceStart) * 0.5 + sliceStart;
    sliceCenter = pos + fwd.ScaledDirection(mid);
}
