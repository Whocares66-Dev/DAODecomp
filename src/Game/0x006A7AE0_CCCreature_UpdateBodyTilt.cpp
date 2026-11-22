// Candidate for 0x006A7AE0 CCCreature::UpdateBodyTilt. Check: python tools/daocheck.py <this file>
#include <math.h>

// The shared Quaternion header omits the nontrivial copy constructor and empty
// destructor required by this function's by-value temporary lifetime.

#include <dao_x87.h>
#include <math.h>
#include <xmmintrin.h>

struct Vector3 {
    float x, y, z;
    Vector3() {}
    Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
    static __forceinline Vector3* UnitX() { static Vector3 s_vector(1.0f, 0.0f, 0.0f); return &s_vector; }
    static __forceinline Vector3* UnitY() { static Vector3 s_vector(0.0f, 1.0f, 0.0f); return &s_vector; }
    static __forceinline Vector3* UnitZ() { static Vector3 s_vector(0.0f, 0.0f, 1.0f); return &s_vector; }
    static Vector3* Normalized(Vector3* __restrict out, const Vector3* v);
    static int Equals(const Vector3* a, const Vector3* b);
    static Vector3* NormalizedOrXAxis(Vector3* out, const Vector3* in);
    __forceinline void SetX(float value) { x = value; }
    __forceinline void SetYZ(float y, float z) { this->y = y; this->z = z; }
};

struct __declspec(align(16)) AxisVector3 { float x, y, z; };

struct Vec4 { float x, y, z, w; };

namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    static Vector4f* __cdecl Cross(Vector4f* out, const Vector4f* a, const Vector4f* b);
    static Vector4f* __cdecl SubHomogeneous(Vector4f* out, const Vector4f* a, const Vector4f* b);
    static float __cdecl Dot4(const Vector4f* a, const Vector4f* b);
    static Vector4f* __cdecl NormalizedXYZ(Vector4f* out, const Vector4f* v);
};
}

class Quaternion {
public:
    static Quaternion Multiply(const Quaternion& a, const Quaternion& b);
    static Vector3* RotateVector(Vector3* out, const Quaternion* q, const Vector3* v);
    static Vec4* RotateVector4(Vec4* out, const Quaternion* q, const Vec4* v);
    Quaternion* FromAxisAngle(const float* axis, float angle);
    void Conjugate(Quaternion* __restrict out);
    void GetXAxis(float* out);
    void GetYAxis(float* out);
    void GetZAxis(float* out);
    Vector3* GetYAxis(Vector3* out);
    Vector3* GetZAxis(Vector3* out);
    static Quaternion* __cdecl FromDirectionZUp(Quaternion* out, const Math::Vector4f* dir);
    // UpdateBodyTilt passes a Quaternion by value with scalar floating-point copies.
    Quaternion(const Quaternion& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    ~Quaternion() {}
    Quaternion() {}
    Quaternion(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
    static Quaternion FromTo(const Vector3* from, const Vector3* to);
    static Quaternion FromYawPitchRoll(float yaw, float pitch, float roll);
    static float Yaw(Quaternion* q);
    static float Pitch(Quaternion* q);
    Quaternion& operator=(const Quaternion& o){x=o.x;y=o.y;z=o.z;w=o.w;return *this;}
    AxisVector3 GetXAxis();
    static float Roll(Quaternion q);
    static Quaternion* FromYawPitchRoll(Quaternion* __restrict out, float x, float y, float z);
    void RotateTwoVectors(const Vector3& in0, const Vector3& in1, Vector3& out0, Vector3& out1);
    void Normalize();
    Quaternion Negate();
    float x;  // +0x0 own, 7 files; also: ? x (own, 75 files), ? v (used, 2 files)
    float y;  // +0x4 own, 21 files; also: ? y (own, 61 files)
    float z;  // +0x8 own, 21 files; also: float x, y, z (own, 9 files), float x,y, z (own, 1 files), ? z (own, 51 files)
    float w;  // +0xC own, 34 files [width from tsv]; also: float w (own, 22 files), ? w (own, 23 files), float x,y,z, w (used, 2 files)
};


class AnimBase {
public:
    void* GetOrientation(void* outQuat);
    bool SetOrientation(void* orientation);
};

class CCObject {
public:
    unsigned char IsRootMotionClipHeld();
};

class CCCreature : public CCObject {
public:
    void UpdateTerrainTilt();
    char pad0[0x154];
    AnimBase* anim154;           // 0x154
    char pad1[0xB20 - 0x158];
    int movementState;           // 0xB20
    char pad2[0xB30 - 0xB24];
    float bodyTiltA;             // 0xB30
    float bodyTiltB;             // 0xB34
    float unkB38;         // 0xB38
    float unkB3C;         // 0xB3C
    unsigned char unkB40;
    unsigned char applyAtOnce;   // 0xB41
    void UpdateBodyTilt(float dt);
};

__forceinline float TiltAbs(float v) { return fabsf(v); }
// FUNCTION: 0x006A7AE0
void CCCreature::UpdateBodyTilt(float dt)
{
    static volatile float s_bodyTiltRateScaleMode2 = 0.2f;
    static volatile float s_bodyTiltRateScaleMode1 = 0.8f;
    static volatile float s_bodyTiltRateScaleRootMotion = 0.1f;
    UpdateTerrainTilt();
    float rate = 1.0f;
    if (movementState == 2) rate = s_bodyTiltRateScaleMode2;
    else if (movementState == 1) rate = s_bodyTiltRateScaleMode1;
    else if (movementState == 0 && IsRootMotionClipHeld()) rate = s_bodyTiltRateScaleRootMotion;
    float pitch, roll, yaw;
    Quaternion q;
    anim154->GetOrientation(&q);
    yaw = Quaternion::Yaw(&q);
    pitch = Quaternion::Pitch(&q);
    roll = Quaternion::Roll(q);
    float newPitch;
    float diff = TiltAbs(bodyTiltA - pitch);
    if (diff < 1e-6f || applyAtOnce) newPitch = bodyTiltA;
    else {
        float step = unkB38 * rate * dt < diff ? unkB38 * rate * dt : diff;
        if (bodyTiltA < pitch) step = (float)(step * -1.0);
        newPitch = step + pitch;
    }
    float newRoll;
    diff = TiltAbs(bodyTiltB - roll);
    if (diff < 1e-6f || applyAtOnce) newRoll = bodyTiltB;
    else {
        float step = unkB3C * rate * dt < diff ? unkB3C * rate * dt : diff;
        if (bodyTiltB < roll) step = (float)(step * -1.0);
        newRoll = step + roll;
    }
    if (newPitch == pitch && newRoll == roll) return;
    Quaternion o = Quaternion::FromYawPitchRoll(yaw, newPitch, newRoll);
    anim154->SetOrientation(&o);
}
