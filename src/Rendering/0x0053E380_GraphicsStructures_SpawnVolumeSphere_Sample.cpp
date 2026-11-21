// Candidate for 0x0053E380 GraphicsStructures::SpawnVolumeSphere::Sample.

#include <xmmintrin.h>
extern unsigned g_randomState;

class __declspec(align(16)) Vector3 {
public:
    union { struct { float x, y, z, w; }; __m128 m; };
    class UnitZ {
    public:
        static Vector3 s_vector;
        static int s_guard;
    };
    static Vector3* Normalized(Vector3* out, const Vector3* v);
};

class __declspec(align(16)) Quaternion {
public:
    float x, y, z, w;
    static Quaternion FromYawPitchRoll(float yaw, float pitch, float roll);
    static Vector3* RotateVector(Vector3* out, const Quaternion* q, const Vector3* v);
};

__forceinline float RandomUnitFloat() {
 g_randomState = g_randomState * 0x343fd + 0x269ec3;
 return (float)((float)(int)((g_randomState >> 16) & 0x7fff) * 3.0518509447574615e-05);
}

namespace GraphicsStructures {
class SpawnVolume {
public:
    virtual ~SpawnVolume();
    virtual void vf04();
    virtual void Sample(float* outPosition, float* outNormal, bool within, bool invertNormals, bool normalsAsDirection) = 0;
};

class SpawnVolumeSphere : public SpawnVolume {
public:
    float radius;
    virtual void Sample(float* outPosition, float* outNormal, bool within, bool invertNormals, bool normalsAsDirection);
};
}

// FUNCTION: 0x0053E380
void GraphicsStructures::SpawnVolumeSphere::Sample(float* outPosition, float* outNormal, bool within, bool invertNormals, bool normalsAsDirection)
{
    float r = this->radius;
    if (within) r *= RandomUnitFloat();
    float yaw = (float)(RandomUnitFloat() * 360.0);
    float pitch = (float)(RandomUnitFloat() * 180.0);
    if ((Vector3::UnitZ::s_guard & 1) == 0) {
        Vector3::UnitZ::s_guard = Vector3::UnitZ::s_guard | 1;
        Vector3::UnitZ::s_vector.x = 0.0;
        Vector3::UnitZ::s_vector.y = 0.0;
        Vector3::UnitZ::s_vector.z = 1.0;
    }
    Vector3 rv, n;
    Vector3* p = Vector3::Normalized(&n, Quaternion::RotateVector(&rv, &Quaternion::FromYawPitchRoll(yaw, pitch, 0.0f), &Vector3::UnitZ::s_vector));
    ((Vector3*)outNormal)->m = p->m;
    Vector3 pos;
    pos.x = r * outNormal[0];
    pos.y = outNormal[1] * r;
    pos.z = r * outNormal[2];
    ((Vector3*)outPosition)->m = pos.m;
    if (normalsAsDirection) {
        if (invertNormals) {
            Vector3 neg;
            neg.x = -outNormal[0];
            neg.y = -outNormal[1];
            neg.z = -outNormal[2];
            ((Vector3*)outNormal)->m = neg.m;
        }
    } else {
        if ((Vector3::UnitZ::s_guard & 1) == 0) {
            Vector3::UnitZ::s_guard = Vector3::UnitZ::s_guard | 1;
            Vector3::UnitZ::s_vector.x = 0.0;
            Vector3::UnitZ::s_vector.y = 0.0;
            Vector3::UnitZ::s_vector.z = 1.0;
        }
        ((Vector3*)outNormal)->m = Vector3::UnitZ::s_vector.m;
    }
}
