#include "Quaternion.h"
// Candidate for 0x007CB400 MeleeRing::BuildPlaces.

namespace Core {
class PointerArray {
public:
    void DeleteAllRaw();
};
}

template<class T> class FixedArray {
public:
    T* data;
    unsigned int count;
    void Resize(unsigned int n);
};

namespace ECBase {
template<class T> struct ECStaticArray {
    static T s_default;
};
}

class MeleeRing {
public:
    struct Slot {
        unsigned int id;
        float val;
        Slot() { val = 65505.0f; id = 0xffffffff; }
    };
    class Place {
    public:
        unsigned int lowCorner;
        unsigned int highCorner;
        bool disabled;
        bool nearOnly;
        char pad0[2];
        Slot slot;
        unsigned int bodyMarginId;
        unsigned int claimId;
        unsigned int claimMarginId;
    };
    char pad0[0x10];
    float radius;
    float degreesPerPlace;
    int countIndex;
    char pad1[0x24];
    FixedArray<Math::Vector4f*> corners;
    FixedArray<Place*> places;
    void ClampRadius();
    void ValidateCountIndex();
    void BuildPlaces();
};

void* operator_new(unsigned int size);

__declspec(noinline) void MeleeRing::ClampRadius()
{
    if (radius < 0.000001f)
        radius = 0.000001f;
}

__declspec(noinline) void MeleeRing::ValidateCountIndex()
{
    if (countIndex < 0 || countIndex >= 1)
        countIndex = 0;
}

// FUNCTION: 0x007CB400
void MeleeRing::BuildPlaces()
{
    static unsigned int s_placesPerRing[1] = {40};
    unsigned int i = 0;
    ClampRadius();
    ValidateCountIndex();
    radius = radius + 0.10000000149011612;
    unsigned int count = s_placesPerRing[countIndex];
    float fVar1 = (float)count;
    degreesPerPlace = 360.0 / fVar1;
    ((Core::PointerArray*)&corners)->DeleteAllRaw();
    ((FixedArray<unsigned int>*)&corners)->Resize(count);
    i = 0;
    if (count > 0) {
        do {
            Vector3* unit = Vector3::UnitY();
            float r = radius;
            
            __declspec(align(16)) Math::Vector4f out;
            Vector3* v = Quaternion::RotateVector((Vector3*)&out, &Quaternion::FromYawPitchRoll((float)i * -degreesPerPlace, 0.0f, 0.0f), unit);
            float vx = v->x;
            float vy = v->y;
            float vz = v->z;
            __declspec(align(16)) Math::Vector4f tmp;
            tmp.x = r * vx;
            tmp.y = vy * r;
            tmp.z = r * vz;
            Math::Vector4f* p = new Math::Vector4f;
            if (p != 0) {
                p->x = 0.0f;
                p->y = 0.0f;
                p->z = 0.0f;
                *(__m128*)p = *(__m128*)&tmp;
            } else { p = 0; }
            Math::Vector4f** pp;
            if (i >= corners.count)
                pp = &ECBase::ECStaticArray<Math::Vector4f*>::s_default;
            else
                pp = corners.data + i;
            ++i;
            *pp = p;
        } while (i < count);
    }
    FixedArray<Place*>* placeArray = &places;
    ((Core::PointerArray*)placeArray)->DeleteAllRaw();
    ((FixedArray<unsigned int>*)placeArray)->Resize(count);
    unsigned int j = 0;
    unsigned int last = count - 1;
    if (last != 0) {
        do {
            MeleeRing::Place* pl = (MeleeRing::Place*)operator_new(0x20);
            if (pl != 0) {
                pl->slot.Slot::Slot();
                pl->lowCorner = j;
                pl->highCorner = j + 1;
                pl->disabled = false;
                pl->nearOnly = false;
                pl->bodyMarginId = 0xffffffff;
                pl->claimId = 0xffffffff;
                pl->claimMarginId = 0xffffffff;
            } else { pl = 0; }
            MeleeRing::Place** pp;
            if (j >= placeArray->count)
                pp = &ECBase::ECStaticArray<MeleeRing::Place*>::s_default;
            else
                pp = placeArray->data + j;
            ++j;
            *pp = pl;
        } while (j < last);
    }
    MeleeRing::Place* __restrict pl = (MeleeRing::Place*)operator_new(0x20);
    if (pl != 0) {
        pl->slot.Slot::Slot();
        pl->lowCorner = (volatile unsigned int&)count + pl->slot.id;
        pl->highCorner = 0;
        pl->disabled = false;
        pl->nearOnly = false;
        pl->bodyMarginId = 0xffffffff;
        pl->claimId = 0xffffffff;
        pl->claimMarginId = 0xffffffff;
    } else { pl = 0; }
    Place** pp = last >= placeArray->count ? &ECBase::ECStaticArray<Place*>::s_default : placeArray->data + last;
    *pp = pl;
}




