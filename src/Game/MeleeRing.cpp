// The original translation unit of the object 0x007CACE0..0x007CCD70 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "Math/MathEpsilon.h"
#include "MeleeRing.h"
#include "MeleeRings.h"
#include "CClientExoApp.h"
#include "LodManager.h"
// World.h also carries legacy math helper declarations; keep those distinct
// from MeleeRing.h math types.
#include "Pathfinding/World.h"
#include <algorithm>
#include <utility>
#pragma intrinsic(fabs, sqrt)

// The 16-byte aligned 3-vector the ring code keeps its locals in (the fourth
// float is never written)
struct __declspec(align(16)) AVector3
{
    float x, y, z, w;
    AVector3 operator-(const AVector3 &b) const
    {
        AVector3 r;
        *(__m128 *)&r = _mm_sub_ps(*(__m128 *)this, *(__m128 *)&b);
        return r;
    }
};

namespace std
{
template <> void list<unsigned int>::push_back(const unsigned int &);

}

namespace Angle
{
float Wrap(float, float, float);

}

extern CClientExoApp *g_clientExoApp;

namespace Geometry
{
bool __cdecl SegmentMeetsCircle(const Math::Vector4f *, const Math::Vector4f *, const Math::Vector4f *, float);

bool __cdecl PointInTriangle(Math::Vector4f *, Math::Vector4f *, Math::Vector4f *, Math::Vector4f *);

int __cdecl WithinRadius2D(const Math::Vector4f *, float, const Math::Vector4f *, float);

} // namespace Geometry

#include "Core/PointerArray.h"
#include "IRoomLayout.h"
#include "PtrVector.h"
#include <vector>

extern "C" void _invalid_parameter_noinfo();

__forceinline float Distance(Math::Vector4f *point, const Math::Vector4f &position)
{
    AVector3 p;
    p.x = position.x;
    p.y = position.y;
    p.z = position.z;
    AVector3 d;
    *(__m128 *)&d = _mm_sub_ps(*(__m128 *)point, *(__m128 *)&p);
    float q = (d.x * d.x + d.y * d.y) + d.z * d.z;
    return (float)sqrt((double)q);
}

void __cdecl _invalid_parameter_noinfo();

void operator delete(void *) throw();

void *operator new(size_t);

namespace std
{
template __declspec(noinline) void vector<MeleeRing *>::resize(size_type); // 0x0063D330

}

struct __declspec(align(16)) PlaceFacesAwayPair
{
    AVector3 dir;
    AVector3 norm;
};

__declspec(noinline) inline void Core::PointerArray::Free() throw()
{
    ::operator delete(data);
    data = 0;
    count = 0;
}

// MeleeRing tuning constants in .rdata (0x00B230F4 and 0x00B23120; 0x00B230F8 is s_placesPerRing below).
// External linkage keeps the non-COMDAT .rdata constants intact as in DAOrigins.exe.
extern const float kMeleeRingRadiusPad = 0.1f;      // 0x00B230F4
extern const float kMeleeRingMinRadius = 0.000001f; // 0x00B23120

// From src/Game/0x007CACE0_MeleeRing_ClampRadius.cpp
// FUNCTION: 0x007CACE0
void MeleeRing::ClampRadius()
{
    if (radius < kMeleeRingMinRadius)
        radius = kMeleeRingMinRadius;
}

// From src/Game/0x007CAD00_MeleeRing_ValidateCountIndex.cpp
// FUNCTION: 0x007CAD00
void MeleeRing::ValidateCountIndex()
{
    if (countIndex < 0 || countIndex >= 1)
        countIndex = 0;
}

// From src/Game/0x007CAD20_MeleeRing_WrapAngle.cpp
// FUNCTION: 0x007CAD20
void MeleeRing::WrapAngle(void *degrees)
{
    *(float *)degrees = Angle::Wrap(*(float *)degrees, 0.0f, 360.0f);
}

// From src/Game/0x007CAD50_MeleeRing_ArcLength.cpp
// FUNCTION: 0x007CAD50
float __stdcall MeleeRing::ArcLength(float start, float end)
{
    float d = end - start;
    if (end < start)
        d = (360.0 - start) + end;
    return d;
}

// From src/Core/0x007CAD90_Core_PointerArray_DeleteAllRaw.cpp
// FUNCTION: 0x007CAD90
void Core::PointerArray::DeleteAllRaw()
{
    for (unsigned i = 0; i < (unsigned)count; ++i)
    {
        ::operator delete(((void **)data)[i]);
        ((void **)data)[i] = 0;
    }
}

// FUNCTION: 0x007CADD0
template <> inline __declspec(noinline) FixedArray<std::pair<unsigned int, float> >::FixedArray(unsigned int count)
{
    data = 0;
    this->count = count;
    if (count > 0)
    {
        data = reinterpret_cast<std::pair<unsigned int, float> *>(new unsigned __int64[count]());
    }
}

// From src/Game/0x007CAE30_MeleeRing_FloorToPlace.cpp
// FUNCTION: 0x007CAE30
unsigned int MeleeRing::FloorToPlace(float degrees)
{
    unsigned int local;
    float q = degrees / degreesPerPlace;
    float f = (float)floor((double)q);
    local = (unsigned int)f;
    return local;
}

// From src/Game/0x007CAE80_MeleeRing_CeilToPlace.cpp
// FUNCTION: 0x007CAE80
unsigned int MeleeRing::CeilToPlace(float degrees)
{
    float q = degrees / degreesPerPlace;
    float c = (float)ceil((double)q);
    return (unsigned int)c;
}

// From src/Game/0x007CAED0_MeleeRing_PlaceFree.cpp
// FUNCTION: 0x007CAED0
bool MeleeRing::PlaceFree(Place *place, unsigned int id, bool nearOK)
{
    MeleeRing::Place *p = (MeleeRing::Place *)place;
    if (p->disabled)
        return false;
    if (p->nearOnly && !nearOK)
        return false;
    if (p->slot.id != 0xffffffff && p->slot.id != id)
        return false;
    if (p->bodyMarginId != 0xffffffff && p->bodyMarginId != id)
        return false;
    if (p->claimMarginId != 0xffffffff && p->claimMarginId != id)
        return false;
    if (p->claimId != 0xffffffff && p->claimId != id)
        return false;
    return true;
}

// From src/Game/0x007CAF30_MeleeRing_PointAtRingHeight.cpp
// FUNCTION: 0x007CAF30
Math::Vector4f MeleeRing::PointAtRingHeight(const Math::Vector4f &point)
{
    Math::Vector4f r;
    r.x = point.x;
    r.y = point.y;
    r.z = centre.z;
    return r;
}

// From src/Game/0x007CAF60_MeleeRing_PlaceOfPoint.cpp
// FUNCTION: 0x007CAF60
unsigned int MeleeRing::PlaceOfPoint(void *point)
{
    AVector3 d;
    __m128 v = _mm_sub_ps(*(__m128 *)point, _mm_load_ps(&centre.x));
    _mm_store_ps(&d.x, v);
    AVector3 n;
    Vector3::Normalized((Vector3 *)&n, (const Vector3 *)&d);
    float angle = Vector3::SignedAngleBetween(&n, Vector3::UnitY());
    WrapAngle(&angle);
    return FloorToPlace(angle);
}

// From src/Game/0x007CAFF0_MeleeRing_WrapPlaceIndex.cpp
// FUNCTION: 0x007CAFF0
unsigned int MeleeRing::WrapPlaceIndex(int index)
{
    _ReadWriteBarrier();
    unsigned int count = places.count;
    if (index < 0)
        return index + count;
    if (index > (int)(count - 1))
        index = index % (int)count;
    return index;
}

// From src/Game/0x007CB010_MeleeRing_RunFree.cpp
// FUNCTION: 0x007CB010
bool MeleeRing::RunFree(int start, unsigned int span, unsigned int id, bool nearOK)
{
    bool free = true;
    unsigned int distance = 1;
    unsigned int halfSpan = span >> 1;
    if (halfSpan >= distance)
    {
        int left = start - 1;
        do
        {
            unsigned int rightIndex = WrapPlaceIndex(start + distance);
            unsigned int leftIndex = WrapPlaceIndex(left);
            if (PlaceFree(PlaceSlot(rightIndex), id, nearOK) && PlaceFree(PlaceSlot(leftIndex), id, nearOK))
            {
                free = true;
            }
            else
            {
                free = false;
                break;
            }
            --left;
            ++distance;
        } while (distance <= halfSpan);
    }
    return free;
}

// From src/Game/0x007CB0E0_MeleeRing_PointFits.cpp
// FUNCTION: 0x007CB0E0
bool MeleeRing::PointFits(float *point, int areaId, float radius)
{
    Pathfinding::World *world = g_clientExoApp->pathfindingWorld;
    point[2] = world->GetCellHeight(areaId, point);
    AVector3 diff;
    AVector3 dir;
    *(__m128 *)&diff = _mm_sub_ps(*(__m128 *)point, *(__m128 *)&centre);
    Vector3::Normalized((Vector3 *)&dir, (const Vector3 *)&diff);
    float e = (float)fabs((double)Vector3::Elevation((const Vector3 *)&dir));
    if (e <= 60.0)
    {
        if (world->CircleClear(areaId, point, radius, true, false))
        {
            return true;
        }
    }
    return false;
}

// From src/Game/0x007CB180_MeleeRing_ClearDisabled.cpp
// FUNCTION: 0x007CB180
void MeleeRing::ClearDisabled()
{
    unsigned i;
    memset(&i, 0, sizeof(i));
    if (i < places.count)
    {
        do
        {
            Place **slot = ((Place **)places.data) + i;
            ++i;
            (*slot)->disabled = false;
        } while (i < places.count);
    }
}

// From src/Game/0x007CB1A0_MeleeRing_ClearNearOnly.cpp
// FUNCTION: 0x007CB1A0
void MeleeRing::ClearNearOnly()
{
    unsigned i;
    memset(&i, 0, sizeof(i));
    if (i < places.count)
    {
        do
        {
            Place **slot = ((Place **)places.data) + i;
            ++i;
            (*slot)->nearOnly = false;
        } while (i < places.count);
    }
}

// From src/Game/0x007CB1C0_MeleeRing_ClearClaimMargin.cpp
// FUNCTION: 0x007CB1C0
void MeleeRing::ClearClaimMargin(unsigned int id)
{
    unsigned int i = 0;
    if (i < places.count)
    {
        do
        {
            Place *p = PlaceSlot(i);
            if (p->claimMarginId == id)
            {
                Place *q = PlaceSlot(i);
                q->claimMarginId = 0xffffffff;
            }
            i = i + 1;
        } while (i < places.count);
    }
}

// From src/Game/0x007CB200_MeleeRing_ClearBodyMargin.cpp
// FUNCTION: 0x007CB200
void MeleeRing::ClearBodyMargin(unsigned int id)
{
    unsigned int i = 0;
    while (i < places.count)
    {
        if (PlaceSlot(i)->bodyMarginId == id)
        {

            PlaceSlot(i)->bodyMarginId = 0xffffffff;
        }
        ++i;
    }
}

// From src/Game/0x007CB240_MeleeRing_MarkDisabledArc.cpp
// FUNCTION: 0x007CB240
void MeleeRing::MarkDisabledArc(float facing)
{
    unsigned int index;
    unsigned int end;
    ClearDisabled();
    float start = disabledStart;
    float len = ArcLength(start, disabledEnd);
    unsigned int n = CeilToPlace(len);
    if (n > 0)
    {
        start = start + facing;
        WrapAngle(&start);
        index = FloorToPlace(start);
        end = index + n;
        for (; index < end; ++index)
        {
            unsigned int w = WrapPlaceIndex(index);
            Place **pp;
            if (w >= places.count)
                pp = &FixedArray<Place *>::s_default;
            else
                pp = ((Place **)places.data) + w;
            (*pp)->disabled = true;
        }
    }
}

// the same 8-byte-element body (folded at 0x007CADD0)
template <> FixedArray<double>::FixedArray(unsigned int count)
{
    data = 0;
    this->count = count;
    if (count > 0)
    {
        data = new double[count]();
    }
}

// FUNCTION: 0x007CB2F0
template <> void FixedArray<unsigned int>::Resize(unsigned int count)
{
    if (count > 0)
    {
        unsigned int *dst = new unsigned int[count]();
        unsigned int n = this->count;
        if (count < this->count)
            n = count;
        unsigned int i = 0;
        if (n > 0)
        {
            do
            {
                dst[i] = Data()[i];
                ++i;
            } while (i < n);
        }
        ::operator delete(data);
        data = dst;
        this->count = count;
    }
    else
    {
        Free();
    }
}

// From src/Game/0x007CB370_FixedArray_Resize.cpp
// FUNCTION: 0x007CB370
template <> inline __declspec(noinline) void FixedArray<std::pair<unsigned int, float> >::Resize(unsigned int count)
{
    if (count > 0)
    {
        std::pair<unsigned int, float> *dst =
            reinterpret_cast<std::pair<unsigned int, float> *>(new unsigned __int64[count]());
        unsigned int n = this->count;
        if (count < this->count)
            n = count;
        unsigned int i = 0;
        if (n > 0)
        {
            do
            {
                dst[i] = Data()[i];
                ++i;
            } while (i < n);
        }
        ::operator delete(data);
        data = dst;
        this->count = count;
    }
    else
    {
        Free();
    }
}

static const unsigned int s_placesPerRing[1] = {40};

const unsigned int s_ringTableIds[9] = {125, 126, 127, 128, 129, 130, 131, 132, 133};

// From src/Game/0x007CB400_MeleeRing_BuildPlaces.cpp
// FUNCTION: 0x007CB400
void MeleeRing::BuildPlaces()
{
    unsigned int i = 0;
    ClampRadius();
    ValidateCountIndex();
    radius = radius + 0.10000000149011612;
    unsigned int count = s_placesPerRing[countIndex];
    float fVar1 = (float)count;
    degreesPerPlace = 360.0 / fVar1;
    corners.DeleteAllRaw();
    ((FixedArray<unsigned int> *)&corners)->Resize(count);
    i = 0;
    if (count > 0)
    {
        do
        {
            Vector3 *unit = Vector3::UnitY();
            float r = radius;

            __declspec(align(16)) float out[4];
            Vector3 *v = Quaternion::RotateVector(
                (Vector3 *)out, &Quaternion::FromYawPitchRoll((float)i * -degreesPerPlace, 0.0f, 0.0f), unit);
            float vx = v->x;
            float vy = v->y;
            float vz = v->z;
            __declspec(align(16)) float tmp[4];
            tmp[0] = vx * r;
            tmp[1] = vy * r;
            tmp[2] = r * vz;
            Math::Vector4f *p = (Math::Vector4f *)::operator new(sizeof(Math::Vector4f));
            if (p != 0)
            {
                p->x = 0.0f;
                p->y = 0.0f;
                p->z = 0.0f;
                *(__m128 *)p = *(__m128 *)tmp;
            }
            else
            {
                p = 0;
            }
            Math::Vector4f **pp;
            if (i >= corners.count)
                pp = &FixedArray<Math::Vector4f *>::s_default;
            else
                pp = ((Math::Vector4f **)corners.data) + i;
            ++i;
            *pp = p;
        } while (i < count);
    }
    FixedArray<Place *> *placeArray = &places;
    placeArray->DeleteAllRaw();
    ((FixedArray<unsigned int> *)placeArray)->Resize(count);
    unsigned int j = 0;
    unsigned int last = count - 1;
    if (last != 0)
    {
        do
        {
            MeleeRing::Place *pl = (MeleeRing::Place *)::operator new(0x20);
            if (pl != 0)
            {
                pl->slot.Slot::Slot();
                pl->lowCorner = j;
                pl->highCorner = j + 1;
                pl->disabled = false;
                pl->nearOnly = false;
                pl->bodyMarginId = 0xffffffff;
                pl->claimId = 0xffffffff;
                pl->claimMarginId = 0xffffffff;
            }
            else
            {
                pl = 0;
            }
            MeleeRing::Place **pp;
            if (j >= placeArray->count)
                pp = &FixedArray<Place *>::s_default;
            else
                pp = ((Place **)placeArray->data) + j;
            ++j;
            *pp = pl;
        } while (j < last);
    }
    MeleeRing::Place *__restrict pl = (MeleeRing::Place *)::operator new(0x20);
    if (pl != 0)
    {
        pl->slot.Slot::Slot();
        pl->lowCorner = (volatile unsigned int &)count + pl->slot.id;
        pl->highCorner = 0;
        pl->disabled = false;
        pl->nearOnly = false;
        pl->bodyMarginId = 0xffffffff;
        pl->claimId = 0xffffffff;
        pl->claimMarginId = 0xffffffff;
    }
    else
    {
        pl = 0;
    }
    Place **pp = last >= placeArray->count ? &FixedArray<Place *>::s_default : ((Place **)placeArray->data) + last;
    *pp = pl;
}

// From src/Game/0x007CB620_MeleeRing_PlaceMiddle.cpp
// FUNCTION: 0x007CB620
void *MeleeRing::PlaceMiddle(void *param_1, unsigned int *param_2)
{
    Math::Vector4f a, b, r;
    Math::Vector4f **pp;
    if (*param_2 >= (unsigned int)corners.count)
        pp = (Math::Vector4f **)&FixedArray<Math::Vector4f *>::s_default;
    else
        pp = ((Math::Vector4f **)corners.data) + *param_2;
    (*pp)->Add(&a, (const Math::Vector4f *)this);

    unsigned int i1 = param_2[1];
    if (i1 >= (unsigned int)corners.count)
        pp = (Math::Vector4f **)&FixedArray<Math::Vector4f *>::s_default;
    else
        pp = ((Math::Vector4f **)corners.data) + i1;
    (*pp)->Add(&b, (const Math::Vector4f *)this);

    *(__m128 *)&r = _mm_add_ps(*(__m128 *)&a, *(__m128 *)&b);
    Vector3::DivideScalar(param_1, &r, 2.0f);
    return param_1;
}

// From src/Game/0x007CB6B0_MeleeRing_PlaceDirection.cpp
// FUNCTION: 0x007CB6B0
Vector3 *MeleeRing::PlaceDirection(Vector3 *out, unsigned int *index)
{
    AVector3 local = *(AVector3 *)PlaceMiddle(&local, index) - *(AVector3 *)&centre;
    Vector3::Normalized(out, (const Vector3 *)&local);
    return out;
}

// From src/Game/0x007CB700_MeleeRing_PlaceFacesAway.cpp
// FUNCTION: 0x007CB700
bool MeleeRing::PlaceFacesAway(unsigned int *index, const Math::Vector4f *point)
{
    float dot;
    PlaceFacesAwayPair t;
    PlaceDirection((Vector3 *)&t.dir, index);
    __declspec(align(16)) Math::Vector4f diff;
    *(__m128 *)&diff = _mm_sub_ps(*(const __m128 *)point, *(const __m128 *)&centre);
    Vector3::Normalized((Vector3 *)&t.norm, (const Vector3 *)&diff);
    dot = t.dir.x * t.norm.x + t.norm.y * t.dir.y + t.norm.z * t.dir.z;
    if (dot < 0.0f)
        return true;
    return false;
}

// From src/Game/0x007CB790_MeleeRing_PlaceCoveredByCircle.cpp
// FUNCTION: 0x007CB790
bool MeleeRing::PlaceCoveredByCircle(unsigned int *idx, void *circle, float radius)
{
    __declspec(align(16)) Math::Vector4f a, b;
    (*(idx[0] >= corners.count ? &FixedArray<Math::Vector4f *>::s_default : &((Math::Vector4f **)corners.data)[idx[0]]))
        ->Add(&a, (const Math::Vector4f *)this);
    (*(idx[1] >= corners.count ? &FixedArray<Math::Vector4f *>::s_default : &((Math::Vector4f **)corners.data)[idx[1]]))
        ->Add(&b, (const Math::Vector4f *)this);
    if (Geometry::SegmentMeetsCircle((const Math::Vector4f *)this, &a, (const Math::Vector4f *)circle, radius))
        return true;
    if (Geometry::SegmentMeetsCircle(&a, &b, (const Math::Vector4f *)circle, radius))
        return true;
    if (Geometry::SegmentMeetsCircle(&b, (const Math::Vector4f *)this, (const Math::Vector4f *)circle, radius))
        return true;
    return Geometry::PointInTriangle((Math::Vector4f *)circle, (Math::Vector4f *)this, &a, &b) ? true : false;
}

// From src/Game/0x007CB870_MeleeRing_MarkClaimMargin.cpp
// FUNCTION: 0x007CB870
void MeleeRing::MarkClaimMargin(int from, int to, unsigned int id)
{
    unsigned int i = 0;
    do
    {
        unsigned int w = WrapPlaceIndex(from);
        if (PlaceSlot(w)->claimMarginId == 0xffffffff)
            PlaceSlot(w)->claimMarginId = id;
        ++i;
        --from;
    } while (i <= s_claimMarginPlaces);

    i = 0;
    do
    {
        unsigned int w = WrapPlaceIndex(i + to);
        if (PlaceSlot(w)->claimMarginId == 0xffffffff)
            PlaceSlot(w)->claimMarginId = id;
        ++i;
    } while (i <= s_claimMarginPlaces);
}

unsigned int MeleeRing::s_markMarginPlaces = 1;

// From src/Game/0x007CB920_MeleeRing_MarkMargin.cpp
// FUNCTION: 0x007CB920
void MeleeRing::MarkMargin(int low, int high, unsigned int id)
{
    unsigned int mx = s_markMarginPlaces;
    if (s_markMarginPlaces <= s_claimMarginPlaces)
        mx = s_claimMarginPlaces;
    int i = low;
    int n = mx + 1;
    do
    {
        unsigned int idx = WrapPlaceIndex(i);
        if (PlaceSlot(idx)->bodyMarginId == -1)
            PlaceSlot(idx)->bodyMarginId = id;
        i = i - 1;
        n = n - 1;
    } while (n != 0);
    unsigned int k = 0;
    do
    {
        unsigned int idx = WrapPlaceIndex(k + high);
        if (PlaceSlot(idx)->bodyMarginId == -1)
            PlaceSlot(idx)->bodyMarginId = id;
        k = k + 1;
    } while (k <= mx);
}

// From src/Game/0x007CB9E0_MeleeRing_WidthInPlaces.cpp
// FUNCTION: 0x007CB9E0
unsigned int MeleeRing::WidthInPlaces(float width)
{
    MeleeRing::Place **pp = &FixedArray<Place *>::s_default;
    if (places.Size() > 0)
        pp = ((Place **)places.data);
    float r = radius;
    float dir[4];
    float *d = (float *)PlaceDirection((Vector3 *)dir, &(*pp)->lowCorner);
    unsigned int result = 1;
    unsigned int i = 1;
    __declspec(align(16)) float tmp[4];
    tmp[0] = d[0] * r;
    tmp[1] = d[1] * r;
    tmp[2] = r * d[2];
    __declspec(align(16)) float sum[4];
    *(__m128 *)sum = _mm_add_ps(*(__m128 *)&centre, _mm_load_ps(tmp));
    for (; i < places.Size(); ++i)
    {
        MeleeRing::Place **slot = &PlaceSlot(i);
        if (!PlaceCoveredByCircle(&(*slot)->lowCorner, sum, width))
            return result;
        result = result + 2;
    }
    return result;
}

// From src/Game/0x007CBA90_MeleeRing_StandPoint.cpp
__forceinline Math::Vector4f MakeVector4f(__m128 v)
{
    Math::Vector4f r;
    r.v = v;
    return r;
}

float MeleeRing::s_standPointStepFraction = 0.1f;

// FUNCTION: 0x007CBA90
bool MeleeRing::StandPoint(Math::Vector4f *out, unsigned int index, unsigned int areaId, float dist, float den,
                           float space, bool nearOK)
{
    Math::Vector4f *o = out;
    MeleeRing::Place **pp;
    if (index >= places.count)
        pp = &FixedArray<Place *>::s_default;
    else
        pp = ((Place **)places.data) + index;

    AVector3 dir;
    PlaceDirection((Vector3 *)&dir, &(*pp)->index);

    AVector3 sc;
    sc.x = dir.x * den;
    sc.y = dir.y * den;
    sc.z = dir.z * den;

    AVector3 pt;
    *(__m128 *)&pt = _mm_add_ps(*(__m128 *)&centre, *(__m128 *)&sc);
    if (PointFits((float *)&pt, areaId, space))
    {
        *(__m128 *)o = *(__m128 *)&pt;
        return true;
    }
    if (nearOK)
    {
        double fVar1 = s_standPointStepFraction * (den - dist);
        float fVar2 = (float)(fVar1 > s_standPointMinStep ? fVar1 : s_standPointMinStep);

        float r = den - fVar2;
        double dd = dist;
        if (dd < r)
        {
            do
            {
                AVector3 sc2;
                Math::Vector4f c = MakeVector4f(*(__m128 *)&centre);
                sc2.x = *(volatile float *)&dir.x * r;
                sc2.y = *(volatile float *)&dir.y * r;
                sc2.z = dir.z * r;
                c.v = _mm_add_ps(c.v, *(__m128 *)&sc2);
                *(__m128 *)&pt = c.v;
                if (PointFits((float *)&pt, areaId, space))
                {
                    *(__m128 *)o = *(__m128 *)&pt;
                    return true;
                }
                r = r - fVar2;
            } while (dd < r);
        }
    }
    return false;
}

// From src/Game/0x007CBBF0_MeleeRing_ClearBody.cpp
// FUNCTION: 0x007CBBF0
void MeleeRing::ClearBody(unsigned int id)
{
    float k = 65505.0f;
    unsigned int i = 0;
    if (i < places.count)
    {
        do
        {
            Place *p = PlaceSlot(i);
            if (p->slot.id == id)
            {
                Place *q = PlaceSlot(i);
                q->slot.Clear();
            }
            i = i + 1;
        } while (i < places.count);
    }
    ClearBodyMargin(id);
}

// From src/Game/0x007CBC50_MeleeRings_ClearBody.cpp
// FUNCTION: 0x007CBC50
void MeleeRings::ClearBody(unsigned int id)
{
    for (unsigned int i = 0; i < rings.size(); ++i)
    {
        Slot(i)->ClearBody(id);
    }
}

unsigned int MeleeRing::s_claimMarginPlaces = 1;

float MeleeRing::s_standPointMinStep = 0.01f;

// folded in the exe with Stub::SetFloatPair_0x1C (0x00586420)
__declspec(noinline) void MeleeRing::SetDisabledArc(float start, float end)
{
    disabledStart = start;
    disabledEnd = end;
}

static __forceinline float RingDistance(Math::Vector4f *point, const Math::Vector4f &position)
{
    __declspec(align(16)) Math::Vector4f p;
    p.x = position.x;
    p.y = position.y;
    p.z = position.z;
    __declspec(align(16)) Math::Vector4f d;
    *(__m128 *)&d = _mm_sub_ps(*(__m128 *)point, *(__m128 *)&p);
    float q = (d.x * d.x + d.y * d.y) + d.z * d.z;
    return sqrtf(q);
}

template <>
__forceinline void std::swap<unsigned int, float>(std::pair<unsigned int, float> &left,
                                                  std::pair<unsigned int, float> &right)
{
    std::pair<unsigned int, float> tmp = left;
    left = right;
    right = tmp;
}

struct LodLess
{
    bool operator()(const std::pair<unsigned int, float> &a, const std::pair<unsigned int, float> &b) const
    {
        return a.second < b.second;
    }
};

// From src/Game/0x007CBCA0_MeleeRings_BuildEdgeDistanceKeys.cpp
// FUNCTION: 0x007CBCA0
void MeleeRings::BuildEdgeDistanceKeys(FixedArray<std::pair<unsigned, float> > *keys, Math::Vector4f *point)
{
    keys->Resize(rings.InlineSize());
    unsigned count = keys->count;
    for (unsigned i = 0; i < count; ++i)
    {
        (i >= count ? s_emptyEdgeKey : keys->Data()[i]).first = i;
        float dist = RingDistance(point, Slot(i)->centre);
        float radius = Slot(i)->radius;
        (i >= keys->count ? s_emptyEdgeKey : keys->Data()[i]).second = dist - radius;
        count = keys->count;
    }
}

// From src/Game/0x007CBDD0_MeleeRing_Clear.cpp

template <class T> static __forceinline typename std::list<T>::size_type CallListSize(const std::list<T> *v)
{
    __pragma(inline_depth(0)) typename std::list<T>::size_type n = v->size();
    __pragma(inline_depth(255)) return n;
}

// FUNCTION: 0x007CBDD0
void MeleeRing::Clear()
{
    if (CallListSize(&claimants) > 0)
        return;
    if (updateAlways)
        return;
    for (unsigned int i = 0; i < places.Size();)
    {
        PlaceAt(i)->disabled = false;
        PlaceAt(i)->nearOnly = false;
        Place *p = PlaceAt(i);
        Slot *s = &p->slot;
        s->val = 65505.0f;
        s->id = -1;
        PlaceAt(i)->bodyMarginId = -1;
        PlaceAt(i)->claimId = -1;
        PlaceAt(i++)->claimMarginId = -1;
    }
}

// From src/Game/0x007CBF30_MeleeRing_MeleeRing.cpp
// FUNCTION: 0x007CBF30
MeleeRing::MeleeRing()
    : centre(0.0f, 0.0f, 0.0f), disabledStart(0.0f), disabledEnd(0.0f), claimants(0), corners(0), places(0)
{
    radius = 0.0f;
    countIndex = 0;
    offset = 0.0f;
    updateAlways = false;
    crustId = 0;
}

// From src/Game/0x007CBFC0_MeleeRing_MeleeRing.cpp
// FUNCTION: 0x007CBFC0
MeleeRing::~MeleeRing() throw()
{
    corners.DeleteAllRaw();
    places.DeleteAllRaw();
}

// From src/Game/0x007CC000_MeleeRing_ReleaseClaim.cpp
// FUNCTION: 0x007CC000
void MeleeRing::ReleaseClaim(unsigned int id)
{
    unsigned int i = 0;
    unsigned int want = id;
    if (i < places.count)
    {
        _ReadWriteBarrier();
        do
        {
            Place *p = PlaceSlot(i);
            if (p->claimId == want)
            {
                Place *q = PlaceSlot(i);
                q->claimId = 0xffffffff;
            }
            i = i + 1;
        } while (i < places.count);
    }
    ClearClaimMargin(want);
    claimants.ListRemoveValue(&id);
}

// From src/Game/0x007CC060_MeleeRings_ReleaseClaim.cpp
// FUNCTION: 0x007CC060
void MeleeRings::ReleaseClaim(unsigned int id)
{
    for (unsigned int i = 0; i < rings.size(); ++i)
    {
        Slot(i)->ReleaseClaim(id);
    }
}

// FUNCTION: 0x007CC1A0
MeleeRing *MeleeRings::NearestUsableRing(unsigned int *param_1)
{
    unsigned int i = 0;
    FixedArray<std::pair<unsigned int, float> > keys(i);
    BuildEdgeDistanceKeys(&keys, (Math::Vector4f *)param_1);
    std::sort(keys.Data(), keys.Data() + keys.Size(), LodLess());
    for (; i < keys.Size(); ++i)
    {
        std::pair<unsigned int, float> *e = (i >= keys.Size()) ? &s_emptyEdgeKey : &keys.Data()[i];
        MeleeRing *ring = Slot(e->first);
        typedef float(__thiscall * ArcLengthCall)(MeleeRing *, float, float);
        if (!(((ArcLengthCall)&MeleeRing::ArcLength)(ring, ring->disabledStart, ring->disabledEnd) >= 360.0f))
        {
            return ring;
        }
    }
    return 0;
}

// From src/Game/0x007CC2B0_MeleeRing_Claim.cpp
// FUNCTION: 0x007CC2B0
bool MeleeRing::Claim(Math::Vector4f *out, unsigned int id, unsigned int areaId, const Math::Vector4f *position,
                      float space, float offset, bool claim)
{
    if (ArcLength(disabledStart, disabledEnd) >= 360.0f)
        return false;
    {
        Math::Vector4f point = PointAtRingHeight(*position);
        float standRadius = (radius - 0.10000000149011612) + space + offset;
        unsigned int width = WidthInPlaces((radius / standRadius) * space);
        unsigned int centrePlace = PlaceOfPoint(&point);
        *(__m128 *)&point = _mm_sub_ps(_mm_load_ps(&point.x), *(__m128 *)&centre);
        float distance = sqrtf(point.x * point.x + point.y * point.y + point.z * point.z);
        bool nearOK = distance < standRadius;
        unsigned int span = width - 1;
        int direction = 1;
        unsigned int step = 0;
        unsigned int index;
        volatile unsigned int iteration;
        do
        {
            iteration = ++step;
            index = WrapPlaceIndex((step >> 1) * direction + centrePlace);
            Place *&place =
                *(index >= places.count ? &FixedArray<Place *>::s_default : &((Place **)places.data)[index]);
            unsigned int claimant = (volatile unsigned int &)id;
            if (PlaceFree(place, claimant, nearOK) && RunFree(index, (volatile unsigned int &)span, claimant, nearOK) &&
                StandPoint(out, index, areaId, distance, standRadius, space, nearOK))
            {
                width = index; // Reuse the width variable for the selected place.
                if (width == 0xffffffff)
                    return false;
                if (claim)
                {
                    unsigned int half = span >> 1;
                    index = -(int)half;
                    if ((int)index <= (int)half)
                    {
                        do
                        {
                            unsigned int slot = WrapPlaceIndex(index + width);
                            Place *claimedPlace = *(slot >= places.count ? &FixedArray<Place *>::s_default
                                                                         : &((Place **)places.data)[slot]);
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

// From src/Game/0x007CC4F0_MeleeRing_GetBodiesInArc.cpp
// FUNCTION: 0x007CC4F0
void MeleeRing::GetBodiesInArc(ECBase::ECDynArray<unsigned int> *out, float start, float end)
{
    WrapAngle(&start);
    WrapAngle(&end);
    unsigned int index = FloorToPlace(start);
    typedef float(__thiscall * ArcLengthCall)(MeleeRing *, float, float);
    unsigned int count = CeilToPlace(((ArcLengthCall)&MeleeRing::ArcLength)(this, start, end));
    unsigned int first = index;
    for (; index < first + count; ++index)
    {
        unsigned int w = WrapPlaceIndex(index);
        Place **pp;
        if (w >= places.count)
            pp = &FixedArray<Place *>::s_default;
        else
            pp = ((Place **)places.data) + w;
        Place *place = *pp;
        if (place->slot.id != 0xFFFFFFFFu)
        {
            *(unsigned int *)&start = place->slot.id;
            _ReadWriteBarrier();
            if (out->IndexOf(*(unsigned int *)&start) == -1)
                ((std::vector<void *> *)out)
                    ->push_back((void *const &)*(void **)&start); // the exe folds this call into the
                                                                  // pointer-vector push_back 0x006F1340
        }
    }
}

// From src/Game/0x007CC5B0_MeleeRings_ClaimNearest.cpp
// FUNCTION: 0x007CC5B0
unsigned char MeleeRings::ClaimNearest(void *out, unsigned int attackerId, void *area, void *position, float space,
                                       float offset, unsigned char claim)
{
    if (claim != 0)
    {
        ReleaseClaim(attackerId);
    }
    unsigned int i = 0;
    FixedArray<std::pair<unsigned int, float> > keys(i);
    BuildEdgeDistanceKeys(&keys, (Math::Vector4f *)position);
    std::sort(keys.Data(), keys.Data() + keys.Size(), LodLess());
    for (; i < keys.Size(); ++i)
    {
        std::pair<unsigned int, float> *e = (i >= keys.Size()) ? &s_emptyEdgeKey : &keys.Data()[i];
        MeleeRing *ring = Slot(e->first);
        if (ring->Claim((Math::Vector4f *)out, attackerId, (unsigned int)area, (const Math::Vector4f *)position, space,
                        offset, *(bool *)&claim))
        {
            return 1;
        }
    }
    return 0;
}

// From src/Game/0x007CC6E0_MeleeRings_GetBodiesInArc.cpp
// FUNCTION: 0x007CC6E0
void MeleeRings::GetBodiesInArc(void *out, float start, float end, unsigned ringIndex)
{
    if (rings.InlineSize() > ringIndex)
        Slot(ringIndex)->GetBodiesInArc((ECBase::ECDynArray<unsigned int> *)out, start, end);
}

// From src/Game/0x007CC730_MeleeRing_PlacesCoveredBy.cpp
// FUNCTION: 0x007CC730
void MeleeRing::PlacesCoveredBy(ECBase::ECDynArray<int> *out, Math::Vector4f *point, float radius)
{
    if (!static_cast<unsigned char>(Geometry::WithinRadius2D(point, radius, &centre, this->radius)))
        return;
    unsigned int index = PlaceOfPoint(point);
    int v = static_cast<int>(index);
    out->push_back(v);
    unsigned int k = 1;
    if (places.count > 1)
    {

        do
        {
            v = static_cast<int>(WrapPlaceIndex(index + k));
            Place *p = *(static_cast<unsigned int>(v) >= places.count ? &FixedArray<Place *>::s_default
                                                                      : &((Place **)places.data)[v]);
            if (p->nearOnly || PlaceFacesAway(&p->lowCorner, point) ||
                !PlaceCoveredByCircle(&p->lowCorner, point, radius))
                break;
            out->push_back(v);
            ++k;
        } while (k < places.count);
    }
    k = 1;
    if (places.count > 1)
    {

        do
        {
            v = static_cast<int>(WrapPlaceIndex(index - k));
            Place *p = *(static_cast<unsigned int>(v) >= places.count ? &FixedArray<Place *>::s_default
                                                                      : &((Place **)places.data)[v]);
            if (p->nearOnly || PlaceFacesAway(&p->lowCorner, *(Math::Vector4f *volatile *)&point) ||
                !PlaceCoveredByCircle(&p->lowCorner, *(Math::Vector4f *volatile *)&point, radius))
                break;
            out->push_back(v);
            ++k;

        } while (k < places.count);
    }
}

// From src/Game/0x007CC870_MeleeRing_MarkPerceivedBody.cpp
// FUNCTION: 0x007CC870
void MeleeRing::MarkPerceivedBody(unsigned int id, const Math::Vector4f &position, float radius)
{
    ClearBody(id);
    Math::Vector4f p = PointAtRingHeight(position);
    __declspec(align(16)) Math::Vector4f d;
    __declspec(align(16)) Math::Vector4f copy;
    __m128 cv = _mm_load_ps((float *)&centre);
    __m128 pv = _mm_load_ps((float *)&p);
    _mm_store_ps((float *)&d, _mm_sub_ps(pv, cv));
    _mm_store_ps((float *)&copy, _mm_load_ps((float *)&d));
    float dist2 = d.x * d.x + d.y * d.y + d.z * d.z;
    float dist = sqrtf(dist2);
    _mm_store_ps((float *)&d, _mm_load_ps((float *)&copy));
    __declspec(align(16)) Math::Vector4f q;
    q.x = p.x;
    q.y = p.y;
    q.z = p.z;
    if (dist < this->radius && (float)(d.x * d.x + d.y * d.y + d.z * d.z) > kMeleeRingMinRadius)
    {
        float r = this->radius;

        Vector3 *np = Vector3::Normalized((Vector3 *)&copy, (Vector3 *)&d);
        __m128 base = *(const __m128 *)&centre;
        float sx = np->x * r;
        struct
        {
            volatile float z, y;
        } scaled;
        scaled.y = np->y * r;
        scaled.z = np->z * r;
        d.x = sx;
        d.y = scaled.y;
        d.z = scaled.z;
        _mm_store_ps((float *)&q, _mm_add_ps(base, *(const __m128 *)&d));
    }
    markPlaces(id, p, q, radius, dist);
}

// From src/Game/0x007CCAE0_MeleeRings_Clear.cpp
// FUNCTION: 0x007CCAE0
void MeleeRings::Clear(bool freeStorage)
{
    unsigned int count = rings.InlineSize();
    for (unsigned int i = 0; i < count; ++i)
    {
        MeleeRing *ring = rings.CheckedAt(i);
        if (ring != 0)
        {
            ring->~MeleeRing();
            operator delete(ring);
        }
    }
    if (freeStorage)
    {
        rings.clear();
        std::vector<MeleeRing *>().swap(rings);
    }
    else
    {
        rings.resize(0, 0);
    }
}

// From src/Game/0x007CCC00_MeleeRings_MeleeRings.cpp
// FUNCTION: 0x007CCC00
MeleeRings::MeleeRings() : rings(0)
{
}

// From src/Game/0x007CCC10_MeleeRings_DestroyRings.cpp
// FUNCTION: 0x007CCC10
void MeleeRings::DestroyRings()
{
    Clear(true);
}

// FUNCTION: 0x007CCC20
void MeleeRings::Destroy()
{
    DestroyRings();
}

// From src/Game/0x007CCC30_MeleeRings_At.cpp
// FUNCTION: 0x007CCC30
MeleeRing *MeleeRings::At(unsigned int index)
{
    unsigned int count = rings.InlineSize();
    if (index >= count)
    {
        int extra = (int)(index - count) + 1;
        rings.resize(extra + count);
    }
    for (unsigned int i = count; i < rings.size(); ++i)
    {
        Slot(i) = new MeleeRing();
    }
    return Slot(index);
}

// From src/Game/0x007CCD20_MeleeRings_MeleeRings.cpp
// FUNCTION: 0x007CCD20
MeleeRings::~MeleeRings()
{
    DestroyRings();
}

std::pair<unsigned, float> MeleeRings::s_emptyEdgeKey;
