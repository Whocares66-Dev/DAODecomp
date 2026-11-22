#include <math.h>
#include <xmmintrin.h>

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> struct ECDynArray;
template<class T> struct ECStaticArray {
    static T s_default;
};
}

namespace std {
template<class T> class vector {
public:
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int allocator;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned int size() const {
        return first == 0 ? 0 : last - first;
    }
    __forceinline T& operator[](unsigned int i) {
        if (i >= size()) _invalid_parameter_noinfo();
        return first[i];
    }
};
}

namespace ECBase {
template<class T> struct ECDynArray : std::vector<T> {
    static T s_default;
    explicit ECDynArray(unsigned int n) : std::vector<T>(n) {}
    __forceinline T& operator[](unsigned int i) {
        return i < this->size() ? std::vector<T>::operator[](i) : (T&)ECDynArray<int>::s_default;
    }
};
}

namespace Math {
struct __declspec(align(16)) Vector4f { float x, y, z, w; };
}
struct __declspec(align(16)) Vec3 { float x, y, z; };

class Vector3 {
public:
    float x, y, z;
    static Vector3* Normalized(Vector3* __restrict out, const Vector3* v);
};

class Core {
public:
    template<class T> void VectorReserveIfLarger(unsigned int size);
};

class MeleeRing {
public:
    class Place {
    public:
        char pad0[0xc];
        unsigned int bodyId;
        float bodyDistance;
        unsigned int bodyMarginId;
        unsigned int claimId;
        unsigned int claimMarginId;
    };
    Math::Vector4f centre;
    float radius;
    float degreesPerPlace;
    int countIndex;
    float disabledStart;
    float disabledEnd;
    char pad1[0x24];
    template<class T> struct FixedArray {
        T* data;
        unsigned int count;
        __forceinline T& operator[](unsigned int i) {
            return i >= count ? ECBase::ECStaticArray<T>::s_default : data[i];
        }
    };
    FixedArray<Place*> places;
    Vec3 PointAtRingHeight(const Vec3& point);
    unsigned int PlaceOfPoint(void* point);
    void MarkMargin(int low, int high, unsigned int id);
    void ClearBody(unsigned int id);
    void PlacesCoveredBy(std::vector<unsigned int>* out, Math::Vector4f* point, float radius);
    __forceinline void markPlaces(unsigned int id, Vec3& p, Math::Vector4f& q, float radius, float dist) {
        unsigned int i = 0;
        ECBase::ECDynArray<unsigned int> hits(i);
        ((Core*)&hits)->VectorReserveIfLarger<unsigned int>(places.count >> 1);
        PlacesCoveredBy(&hits, &q, radius);
        unsigned int count = hits.size();
        for (i = 0; i < count; ++i) {
            Place* pl = places[hits[i]];
            if (pl->bodyId == 0xffffffff || dist < pl->bodyDistance) {
                pl->bodyDistance = dist;
                pl->bodyId = id;
            }
            pl->claimId = -1;
            pl->claimMarginId = -1;
            pl->bodyMarginId = -1;
        }
        if (count > 0) {
            unsigned int idx = PlaceOfPoint(&p);
            unsigned int h = (count - 1) >> 1;
            MarkMargin((int)(idx - h) - 1, (int)(idx + h + 1), id);
        }
    }
    void MarkPerceivedBody(unsigned int id, const Vec3& position, float radius);
};

__declspec(noinline) Vec3 MeleeRing::PointAtRingHeight(const Vec3& point)
{
    Vec3 r;
    r.x = point.x;
    r.y = point.y;
    r.z = centre.z;
    return r;
}

// FUNCTION: 0x007CC870
void MeleeRing::MarkPerceivedBody(unsigned int id, const Vec3& position, float radius)
{
    ClearBody(id);
    Vec3 p = PointAtRingHeight(position);
    Math::Vector4f d;
    Math::Vector4f copy;
    __m128 cv = _mm_load_ps((float*)&centre);
    __m128 pv = _mm_load_ps((float*)&p);
    _mm_store_ps((float*)&d, _mm_sub_ps(pv, cv));
    _mm_store_ps((float*)&copy, _mm_load_ps((float*)&d));
    float dist2 = d.x*d.x + d.y*d.y + d.z*d.z;
    float dist = sqrtf(dist2);
    _mm_store_ps((float*)&d, _mm_load_ps((float*)&copy));
    Math::Vector4f q;
    q.x = p.x;
    q.y = p.y;
    q.z = p.z;
    if (dist < this->radius && (float)(d.x*d.x + d.y*d.y + d.z*d.z) > 0.000001f) {
        float r = this->radius;

        Vector3* np = Vector3::Normalized((Vector3*)&copy, (Vector3*)&d);
        __m128 base = *(const __m128*)&centre;
        float sx = np->x * r;
        struct { volatile float z, y; } scaled;
        scaled.y = np->y * r;
        scaled.z = np->z * r;
        d.x = sx;
        d.y = scaled.y;
        d.z = scaled.z;
        _mm_store_ps((float*)&q, _mm_add_ps(base, *(const __m128*)&d));
    }
    markPlaces(id, p, q, radius, dist);
}
