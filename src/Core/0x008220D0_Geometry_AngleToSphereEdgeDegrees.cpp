#include <xmmintrin.h>

struct __declspec(align(16)) Vec4f {
    float x, y, z, w;
};


__forceinline __m128 addv(__m128 a, const Vec4f* b) { return _mm_add_ps(a, _mm_load_ps(&b->x)); }
__forceinline __m128 addp(const Vec4f* b, __m128 a) { return _mm_add_ps(_mm_load_ps(&b->x), a); }
__forceinline __m128 subv(__m128 a, const Vec4f* b) { return _mm_sub_ps(a, _mm_load_ps(&b->x)); }
__forceinline void sum(Vec4f* v, __m128 a, const Vec4f* b) { _mm_store_ps(&v->x, _mm_sub_ps(_mm_add_ps(a, _mm_load_ps(&v->x)), _mm_load_ps(&b->x))); }
__forceinline void sum2(__m128 a, Vec4f* v, const Vec4f* b) { _mm_store_ps(&v->x, _mm_sub_ps(_mm_add_ps(a, _mm_load_ps(&v->x)), _mm_load_ps(&b->x))); }
__forceinline void sum3(Vec4f* v, const Vec4f* b, __m128 a) { _mm_store_ps(&v->x, _mm_sub_ps(_mm_add_ps(_mm_load_ps(&v->x), a), _mm_load_ps(&b->x))); }

class Vector3 {
public:
    float x, y, z;
    static Vector3* Normalized(Vector3* out, const Vector3* v);
    static float AngleBetweenUnitDegrees(void* a, void* b);
};

class Geometry {
public:
    static float __stdcall AngleToSphereEdgeDegrees(const Vec4f* start, const Vec4f* end, const Vec4f* point, float distance);
};

// FUNCTION: 0x008220D0
float __stdcall Geometry::AngleToSphereEdgeDegrees(const Vec4f* start, const Vec4f* end, const Vec4f* point, float distance)
{
    Vec4f dir;
    const __m128& vs = *(const __m128*)start;
    _mm_store_ps(&dir.x, _mm_sub_ps(_mm_load_ps(&end->x), vs));
    double den = (double)dir.x * dir.x + (double)dir.y * dir.y + (double)dir.z * (double)dir.z;
    double num = (point->y - start->y) * dir.y + (point->x - start->x) * dir.x + (point->z - start->z) * dir.z;
    float t = (float)(num / den);
    Vec4f v;
    v.x = t * dir.x;
    v.y = t * dir.y;
    v.z = t * dir.z;
    *(__m128*)&v = _mm_sub_ps(_mm_add_ps(vs, *(__m128*)&v), *(const __m128*)point);
    Vec4f n;
    Vector3* nn = Vector3::Normalized((Vector3*)&n, (const Vector3*)&v);
    __m128 pv = _mm_load_ps(&point->x);
    v.x = nn->x * distance;
    v.y = nn->y * distance;
    v.z = nn->z * distance;
    *(__m128*)&v = _mm_sub_ps(_mm_add_ps(pv, *(__m128*)&v), *(const __m128*)start);
    Vector3* nd2 = Vector3::Normalized((Vector3*)&n, (const Vector3*)&dir);
    return Vector3::AngleBetweenUnitDegrees(Vector3::Normalized((Vector3*)&dir, (const Vector3*)&v), nd2);
}
