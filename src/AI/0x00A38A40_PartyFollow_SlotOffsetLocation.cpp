#include <math.h>
#include <xmmintrin.h>

struct Vector3 {
    float x;
    float y;
    float z;
    static Vector3* Normalized(Vector3* __restrict out, const Vector3* v);
    static float ToAngle(const Vector3& v);
};

struct Quaternion {
    float x;
    float y;
    float z;
    float w;
    static Quaternion* FromYawPitchRoll(Quaternion* out, float yaw, float pitch, float roll);
    static Vector3* RotateVector(Vector3* out, const Quaternion* q, const Vector3* v);
};

class PartyFollow {
public:
    float slotLength[11];
    int pad0[(0xc18 - 11 * 4) / 4];
    float* SlotOffsetLocation(float* out, float* leaderPos, float* leaderDir);
};

struct __declspec(align(16)) Vec4f {
    float x;
    float y;
    float z;
    float w;
};

// FUNCTION: 0x00A38A40
float* PartyFollow::SlotOffsetLocation(float* out, float* leaderPos, float* leaderDir)
{
    out[0] = leaderPos[0];
    out[1] = leaderPos[1];
    out[2] = leaderPos[2];
    Vec4f rot;
    Vec4f nrm;
    Vec4f buf;
    buf.x = slotLength[0];
    buf.y = slotLength[1];
    buf.z = slotLength[2];
    Quaternion::RotateVector((Vector3*)&rot, Quaternion::FromYawPitchRoll((Quaternion*)&buf, Vector3::ToAngle(*(const Vector3*)leaderDir), 0.0f, 0.0f), Vector3::Normalized((Vector3*)&nrm, (Vector3*)&buf));
    buf.x = slotLength[0];
    buf.y = slotLength[1];
    buf.z = slotLength[2];
    float sum = buf.x * buf.x + buf.y * buf.y + buf.z * buf.z;
    float len = (float)sqrt(sum);
    __m128 o = *(__m128*)out;
    buf.x = rot.x * len;
    buf.y = rot.y * len;
    buf.z = rot.z * len;
    *(__m128*)out = _mm_add_ps(o, *(__m128*)&buf);
    return out;
}
