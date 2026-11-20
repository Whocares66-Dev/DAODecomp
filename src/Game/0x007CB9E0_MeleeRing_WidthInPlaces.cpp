#include <xmmintrin.h>

namespace ECBase {
template<class T> struct ECStaticArray {
    static T s_default;
};
}

class MeleeRing {
public:
    class Place {
    public:
        float lowCorner[4];
    };
    __m128 centre;
    float radius;
    char pad0[0x34];
    struct PlaceArray {
        Place** data;
        unsigned int count;
        __forceinline unsigned int Size() const { return count; }
        __forceinline Place** SlotAt(unsigned int i)
        {
            return i >= count ? &ECBase::ECStaticArray<Place*>::s_default : &data[i];
        }
    } places;

    float* PlaceDirection(float* out, float* lowCorner);
    bool PlaceCoveredByCircle(float* lowCorner, float* point, float width);
    unsigned int WidthInPlaces(float width);
};

// FUNCTION: 0x007CB9E0
unsigned int MeleeRing::WidthInPlaces(float width)
{
    MeleeRing::Place** pp = &ECBase::ECStaticArray<MeleeRing::Place*>::s_default;
    if (places.Size() > 0)
        pp = places.data;
    float r = radius;
    float dir[4];
    float* d = PlaceDirection(dir, (*pp)->lowCorner);
    unsigned int result = 1;
    unsigned int i = 1;
    __declspec(align(16)) float tmp[4];
    tmp[0] = d[0] * r;
    tmp[1] = d[1] * r;
    tmp[2] = r * d[2];
    __declspec(align(16)) float sum[4];
    *(__m128*)sum = _mm_add_ps(centre, _mm_load_ps(tmp));
    for (; i < places.Size(); ++i) {
        MeleeRing::Place** slot = places.SlotAt(i);
        if (!PlaceCoveredByCircle((*slot)->lowCorner, sum, width))
            return result;
        result = result + 2;
    }
    return result;
}
