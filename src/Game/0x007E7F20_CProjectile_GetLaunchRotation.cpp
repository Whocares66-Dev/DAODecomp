#include <xmmintrin.h>

struct __declspec(align(16)) Vec4 {
    float x, y, z, w;
};

struct Vector3 {
    static void Normalized(void* out, void* in);
    static float Elevation(void* v);
    static float ToAngle(void* v);
};

struct Quaternion {
    float x, y, z, w;
    static Quaternion FromYawPitchRoll(float yaw, float pitch, float roll);
};

struct TwoDimArrayCache {
    void* GetEntry(unsigned int key);
};

extern TwoDimArrayCache g_projectileCache;

struct CProjectile {
    char pad0[0x120];
    Vec4 sourcePosition;
    char pad1[0x4a4 - 0x130];
    int projectileRow;

    void* GetDestination(void* out);
    float ComputeLaunchAngle();
    Quaternion GetLaunchRotation();
};

// FUNCTION: 0x007E7F20
Quaternion CProjectile::GetLaunchRotation()
{
    struct { Vec4 dir; Vec4 d; } s;
    void* p = GetDestination(&s.d);
    _mm_store_ps((float*)&s.d, _mm_sub_ps(*(__m128*)p, *(__m128*)&sourcePosition));
    Vector3::Normalized(&s.dir, &s.d);
    unsigned int row = projectileRow;
    void* entry = g_projectileCache.GetEntry(row);
    float angle;
    if (*((char*)entry + 0x3a) == 0) {
        angle = Vector3::Elevation(&s.dir);
    } else {
        angle = ComputeLaunchAngle();
    }
    return Quaternion::FromYawPitchRoll(Vector3::ToAngle(&s.dir), angle, 0.0f);
}

