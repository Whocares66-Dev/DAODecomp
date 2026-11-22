// Candidate for 0x007CC2B0 MeleeRing::Claim.
#include <math.h>
#include <xmmintrin.h>

namespace std {
template<class T> struct list {
    int pad[4];
    void push_back(const T& v);
};
}

namespace ECBase {
template<class T> struct ECStaticArray {
    static T s_default;
};
}

struct __declspec(align(16)) Vec3 { float x, y, z; };

class MeleeRing {
public:
    class Place {
    public:
        char pad0[0x18];
        unsigned int claimId;
    };
    struct Vec4a {
        float x, y, z, w;
    };
    __declspec(align(16)) Vec4a centre;   // +0x00
    float radius;                          // +0x10
    float degreesPerPlace;                 // +0x14
    int countIndex;                        // +0x18
    float disabledStart;                   // +0x1C
    float disabledEnd;                     // +0x20
    char pad1[0x0C];
    std::list<unsigned int> claimants;     // +0x30
    char pad2[8];
    struct PlaceArray {
        Place** data;
        unsigned int count;
    } places;                              // +0x48

    static float __stdcall ArcLength(float start, float end);
    Vec3 PointAtRingHeight(const Vec3& point);
    unsigned int PlaceOfPoint(const Vec3& point);
    unsigned int WidthInPlaces(float width);
    unsigned int WrapPlaceIndex(int index);
    bool StandPoint(Vec3* out, unsigned int index, unsigned int areaId, float distance, float standRadius, float space, bool nearOK);
    bool PlaceFree(Place* place, unsigned int id, bool nearOK);
    bool RunFree(unsigned int index, unsigned int count, unsigned int id, bool nearOK);
    void MarkClaimMargin(int from, int to, unsigned int id);
    bool Claim(Vec3* out, unsigned int id, unsigned int areaId, const Vec3* position, float space, float offset, bool claim);
};

Vec3 MeleeRing::PointAtRingHeight(const Vec3& point)
{
    Vec3 result;
    result.x = point.x;
    result.y = point.y;
    result.z = centre.z;
    return result;
}

float __stdcall MeleeRing::ArcLength(float start, float end)
{
    float length = end - start;
    if (end < start)
        length = (360.0 - start) + end;
    return length;
}

// FUNCTION: 0x007CC2B0
bool MeleeRing::Claim(Vec3* out, unsigned int id, unsigned int areaId, const Vec3* position, float space, float offset, bool claim)
{
    if (ArcLength(disabledStart, disabledEnd) >= 360.0f) return false;
    {
        Vec3 point = PointAtRingHeight(*position);
        float standRadius = (radius - 0.10000000149011612) + space + offset;
        unsigned int width = WidthInPlaces((radius / standRadius) * space);
        unsigned int centrePlace = PlaceOfPoint(point);
        *(__m128*)&point = _mm_sub_ps(_mm_load_ps(&point.x), *(__m128*)&centre);
        float distance = sqrtf(point.x * point.x + point.y * point.y + point.z * point.z);
        bool nearOK = distance < standRadius;
        unsigned int span = width - 1;
        int direction = 1;
        unsigned int step = 0;
        unsigned int index;
        volatile unsigned int iteration;
        do {
            iteration = ++step;
            index = WrapPlaceIndex((step >> 1) * direction + centrePlace);
            Place*& place = *(index >= places.count ? &ECBase::ECStaticArray<Place*>::s_default : &places.data[index]);
            unsigned int claimant = (volatile unsigned int&)id;
            if (PlaceFree(place, claimant, nearOK) &&
                RunFree(index, (volatile unsigned int&)span, claimant, nearOK) &&
                StandPoint(out, index, areaId, distance, standRadius, space, nearOK)) {
                width = index; // Reuse the width variable for the selected place.
                if (width == 0xffffffff)
                    return false;
                if (claim) {
                    unsigned int half = span >> 1;
                    index = -(int)half;
                    if ((int)index <= (int)half) {
                        do {
                            unsigned int slot = WrapPlaceIndex(index + width);
                            Place* claimedPlace = *(slot >= places.count ? &ECBase::ECStaticArray<Place*>::s_default : &places.data[slot]);
                            ++index;
                            claimedPlace->claimId = id;
                        } while ((int)index <= (int)half);
                    }
                    MarkClaimMargin((width - half) - 1, half + 1 + width, id);
                    claimants.push_back(id);
                }
                return true;
            }
            direction = -direction;
        } while ((step = iteration) <= places.count);
    }
    return false;
}

