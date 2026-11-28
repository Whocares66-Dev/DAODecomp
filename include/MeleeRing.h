#pragma once
#include "Math/Vector4f.h"

#include <math.h>
#include <xmmintrin.h>
#include <string.h>

#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

#include <vector>
#include <list>
#include "ECBase/ECDynArray.h"
#include "Core/ListQueue.h"
#include "ECBase/ECStaticArray.h"
#include "FixedArray.h"
#include "Quaternion.h"
#include "Math/Vector3.h"

class MeleeRing
{
  public:
    static void *operator new(unsigned int size)
    {
        return ::operator new(size);
    }
    __declspec(noinline) void ClampRadius();
    __declspec(noinline) void ValidateCountIndex();
    void WrapAngle(void *degrees);
    static float __stdcall ArcLength(float start, float end);
    unsigned int FloorToPlace(float degrees);
    unsigned int CeilToPlace(float degrees);
    static bool __stdcall PlaceFree(void *place, unsigned int id, bool nearOK);
    __declspec(noinline) Math::Vector4f PointAtRingHeight(const Math::Vector4f &point);
    unsigned int PlaceOfPoint(void *point);
    __declspec(noinline) unsigned int WrapPlaceIndex(int index);
    ~MeleeRing() throw();
    struct Place;
    bool PlaceFree(Place *place, unsigned int id, bool nearOK);
    bool RunFree(int start, unsigned int span, unsigned int id, bool nearOK);
    bool PointFits(float *point, int areaId, float radius);
    void ClearDisabled();
    void ClearNearOnly();
    void ClearClaimMargin(unsigned int id);
    void ClearBodyMargin(unsigned int id);
    void MarkDisabledArc(float facing);
    struct Slot
    {
        unsigned int id;
        float val;
        Slot()
        {
            val = 65505.0f;
            id = 0xffffffff;
        }
        __forceinline void Clear()
        {
            val = 65505.0f;
            id = 0xffffffff;
        }
    };
    void BuildPlaces();
    void *PlaceMiddle(void *param_1, unsigned int *param_2);
    Vector3 *PlaceDirection(Vector3 *out, unsigned int *index);
    bool PlaceFacesAway(unsigned int *index, const Math::Vector4f *point);
    bool PlaceCoveredByCircle(unsigned int *idx, void *circle, float radius);
    static unsigned int s_claimMarginPlaces;
    void MarkClaimMargin(int from, int to, unsigned int id);
    void MarkMargin(int low, int high, unsigned int id);
    float *PlaceDirection(float *out, float *lowCorner);
    bool PlaceCoveredByCircle(float *lowCorner, float *point, float width);
    unsigned int WidthInPlaces(float width);
    static float s_standPointMinStep;
    bool StandPoint(Math::Vector4f *out, unsigned int index, unsigned int areaId, float dist, float den, float space,
                    bool nearOK);
    struct Place
    {
        union {
            unsigned lowCorner;
            unsigned index;
        };
        unsigned highCorner;
        union {
            bool disabled;
        };
        union {
            bool nearOnly;
            bool blocked;
            bool unk9;
        };
        char padA[2];
        Slot slot;
        union {
            unsigned bodyMarginId;
            unsigned slot14;
            int unk14;
        };
        union {
            unsigned claimId;
            unsigned slot18;
            int unk18;
        };
        union {
            unsigned claimMarginId;
            unsigned slot1c;
            int unk1C;
        };
    };
    void ClearBody(unsigned int id);
    __forceinline Place *PlaceAt(unsigned int i)
    {
        return PlaceSlot(i);
    }
    // the inline accessor: the data slot, or the ECStaticArray default past the
    // end
    __forceinline Place *&PlaceSlot(unsigned int i)
    {
        struct View
        {
            Place **data;
            unsigned int count;
        };
        View &v = (View &)places;
        return i >= v.count ? ECBase::ECStaticArray<Place *>::s_default : v.data[i];
    }
    __forceinline static void SetId(int *dst)
    {
        *dst = -1;
    }
    void Clear();
    MeleeRing();
    void ReleaseClaim(unsigned int id);
    __declspec(align(16)) Math::Vector4f centre;
    unsigned int PlaceOfPoint(const Math::Vector4f &point);
    bool RunFree(unsigned int index, unsigned int count, unsigned int id, bool nearOK);
    bool Claim(Math::Vector4f *out, unsigned int id, unsigned int areaId, const Math::Vector4f *position, float space,
               float offset, bool claim);
    void GetBodiesInArc(ECBase::ECDynArray<unsigned int> *out, float start, float end);
    __declspec(noinline) unsigned int PlaceOfPoint(Math::Vector4f *point);
    __declspec(noinline) bool PlaceFacesAway(Place *place, Math::Vector4f *point);
    __declspec(noinline) bool PlaceCoveredByCircle(Place *place, Math::Vector4f *circle, float radius);
    void PlacesCoveredBy(ECBase::ECDynArray<unsigned int> *out, Math::Vector4f *point, float radius);
    __forceinline void markPlaces(unsigned int id, Math::Vector4f &p, Math::Vector4f &q, float radius, float dist)
    {
        unsigned int i = 0;
        ECBase::ECDynArray<unsigned int> hits(i);
        hits.ReserveIfAboveSize(places.Size() >> 1);
        PlacesCoveredBy(&hits, &q, radius);
        unsigned int count = hits.InlineSize();
        for (i = 0; i < count; ++i)
        {
            Place *pl = PlaceSlot(hits[i]);
            if (pl->slot.id == 0xffffffff || dist < pl->slot.val)
            {
                pl->slot.val = dist;
                pl->slot.id = id;
            }
            pl->claimId = -1;
            pl->claimMarginId = -1;
            pl->bodyMarginId = -1;
        }
        if (count > 0)
        {
            unsigned int idx = PlaceOfPoint(&p);
            unsigned int h = (count - 1) >> 1;
            MarkMargin((int)(idx - h) - 1, (int)(idx + h + 1), id);
        }
    }
    void MarkPerceivedBody(unsigned int id, const Math::Vector4f &position, float radius);
    /*__m128 centre;  // +0x0 own, 1 files; also: Math::Vector4f centre (own, 1
     * files), Math::Vector4f centre (own, 1 files), ? centre (own, 7 files);
     * overlapped by weaker: ? cy +0x4, ? cz +0x8, ? unkC +0xC
     */
    float radius;                            // +0x10 own, 11 files; also: ? radius (used, 2 files)
    float degreesPerPlace;                   // +0x14 own, 12 files
    int countIndex;                          // +0x18 own, 13 files
    float disabledStart;                     // +0x1C own, 8 files
    float disabledEnd;                       // +0x20 own, 7 files
    float offset;                            // +0x24 own, 6 files
    bool updateAlways;                       // +0x28 own, 2 files; also: unsigned char updateAlways
                                             // (used, 1 files)
    char pad_0029[0x3];                      // +0x29 unproven
    int crustId;                             // +0x2C own, 2 files; also: int index (used, 1 files)
    Core::ListQueue<unsigned int> claimants; // +0x30 own, 3 files [width from tsv]; also:
                                             // Core::ListQueue<unsigned int> claimants (own, 2 files), Core
                                             // claimants (own, 1 files)
    FixedArray<Math::Vector4f *> corners;    /* Math::Vector4f** cornerData;  //
        +0x40 own, 2 files; also: FixedArray<Math::Vector4f*> corners (own, 1 files),
        FixedArray<unsigned int> corners (own, 1 files), Core::PointerArray corners
        (own, 1 files) int cornerCount;  // +0x44 own, 1 files; also: unsigned int
        cornerCount (own, 1 files)
        */
    FixedArray<Place *> places;              // +0x48 own, 7 files [width from tsv]; also: Place** placesData
                                             // (own, 4 files), PlaceArray places (own, 3 files),
                                             // FixedArray<unsigned int> places (own, 1 files); overlapped by
                                             // weaker: unsigned int placesCount +0x4C, Core::PointerArray
                                             // corners +0x38
};
