#include <xmmintrin.h>

__declspec(align(16)) class Vector3 {
public:
    float x, y, z, w;
    static void __cdecl Normalized(Vector3* __restrict out, const Vector3* in);
    static float __cdecl Elevation(const Vector3* v);
    static float __cdecl ToAngle(const Vector3* v);
};

class Quaternion {
public:
    float x, y, z, w;
    static Quaternion __cdecl FromYawPitchRoll(float yaw, float pitch, float roll);
    void Normalize();
};

class CameraRig {
public:
    char pad0[0x80];
    __m128 rawPosition;
    Quaternion orientation;
    void* FindObject(unsigned int objectId);
    bool UpdateLookAt(float dt, void* record);
};

// FUNCTION: 0x006C3010
bool CameraRig::UpdateLookAt(float dt, void* record)
{
    char* rec = (char*)record;
    __m128 base;
    {
        unsigned int id = *(unsigned int*)(rec + 0x90);
        void* obj = FindObject(id);
        if (obj != 0)
            base = *(__m128*)((char*)obj + 0x120);
        else
            base = *(__m128*)(rec + 0x20);
    }
    Vector3 diff;
    Vector3 dir;
    _mm_store_ps((float*)&diff, _mm_sub_ps(_mm_add_ps(*(__m128*)(rec + 0x10), base), rawPosition));
    Vector3::Normalized(&dir, &diff);
    Quaternion q = Quaternion::FromYawPitchRoll(Vector3::ToAngle(&dir), Vector3::Elevation(&dir), 0.0f);
    q.Normalize();
    orientation.x = q.x;
    orientation.y = q.y;
    orientation.z = q.z;
    orientation.w = q.w;
    return false;
}
