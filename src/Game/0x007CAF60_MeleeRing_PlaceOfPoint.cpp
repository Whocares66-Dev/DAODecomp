#include <xmmintrin.h>

struct __declspec(align(16)) Vec4a { float x, y, z, w; };

struct Vector3 {
    float x, y, z;
    Vector3() {}
    Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
    static void Normalized(void* out, void* in);
    static float SignedAngleBetween(void* a, void* b);
    static Vector3* UnitY() {
        static Vector3 s_vector(0.0f, 1.0f, 0.0f);
        return &s_vector;
    }
};

class MeleeRing {
public:
    Vec4a centre;
    float radius;
    float degreesPerPlace;
    int countIndex;
    float disabledStart;
    float disabledEnd;
    float offset;
    void WrapAngle(void* degrees);
    unsigned int FloorToPlace(float degrees);
    unsigned int PlaceOfPoint(void* point);
};

// FUNCTION: 0x007CAF60
unsigned int MeleeRing::PlaceOfPoint(void* point)
{
    Vec4a d;
    __m128 v = _mm_sub_ps(*(__m128*)point, _mm_load_ps(&centre.x));
    _mm_store_ps(&d.x, v);
    Vec4a n;
    Vector3::Normalized(&n, &d);
    float angle = Vector3::SignedAngleBetween(&n, Vector3::UnitY());
    WrapAngle(&angle);
    return FloorToPlace(angle);
}
