namespace Math {
struct Vector4f {
    float x, y, z;
    float w;
    Vector4f() : x(0.0f), y(0.0f), z(0.0f) {}
    __forceinline float Dot(const Vector4f& o) const { return y * o.y + x * o.x + z * o.z; }
};
}

struct Quaternion {
    float x, y, z, w;
    Quaternion* FromAxisAngle(const float* axis, float angle);
    static Quaternion* FromTo(Quaternion* out, const float* from, const float* to);
    static Quaternion* Multiply(Quaternion* out, const Quaternion& a, const Quaternion& b);
};

struct Vector3 {
    float x, y, z;
    struct UnitZ {
        static Vector3 s_vector;
        static unsigned s_guard;
    };
};

namespace GraphicsStructures {
class MeshParticle {
public:
    MeshParticle();
    void GetOrientation(float* outQuat, const float* dir);

    Math::Vector4f position;      // +0x00
    Math::Vector4f velocity;      // +0x10
    float age;                    // +0x20
    float inverseLife;            // +0x24
    float scale;                  // +0x28
    float rotationSpeed;          // +0x2C
    float flipbookPosition;       // +0x30
    int pad0[3];                  // +0x34
    Math::Vector4f spinAxis;      // +0x40
    float spinAngle;              // +0x50
    bool movementSpreadDisabled;  // +0x54
    int pad1[2];                  // +0x58
};
}

// FUNCTION: 0x005ACA20
void GraphicsStructures::MeshParticle::GetOrientation(float* outQuat, const float* dir)
{
    float len2 = velocity.Dot(velocity);
    Quaternion local_20;
    Quaternion local_10;
    Quaternion* pq;
    if (len2 > 0.0f) {
        pq = Quaternion::FromTo(&local_20, dir, &velocity.x);
    } else {
        if ((Vector3::UnitZ::s_guard & 1) == 0) {
            Vector3::UnitZ::s_guard = Vector3::UnitZ::s_guard | 1;
            Vector3::UnitZ::s_vector.x = 0.0f;
            Vector3::UnitZ::s_vector.y = 0.0f;
            Vector3::UnitZ::s_vector.z = 1.0f;
        }
        pq = Quaternion::FromTo(&local_20, (const float*)&Vector3::UnitZ::s_vector, dir);
    }
    outQuat[0] = pq->x;
    outQuat[1] = pq->y;
    outQuat[2] = pq->z;
    outQuat[3] = pq->w;
    Quaternion* b = local_20.FromAxisAngle(&spinAxis.x, spinAngle);
    Quaternion* m = Quaternion::Multiply(&local_10, *(Quaternion*)outQuat, *b);
    outQuat[0] = m->x;
    outQuat[1] = m->y;
    outQuat[2] = m->z;
    outQuat[3] = m->w;
}
