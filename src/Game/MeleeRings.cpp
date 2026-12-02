#include "MeleeRings.h"

extern "C" void _invalid_parameter_noinfo();

__forceinline float Distance(Math::Vector4f *point, const Math::Vector4f &position)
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

void __cdecl _invalid_parameter_noinfo();

void operator delete(void *) throw();

void *operator new(size_t);

namespace std
{
template <> void vector<unsigned int>::resize(size_type);                       // 0x0063D330
template <> vector<unsigned int>::size_type vector<unsigned int>::size() const; // 0x0067D390
} // namespace std

// From src/Game/0x007CBC50_MeleeRings_ClearBody.cpp
// FUNCTION: 0x007CBC50
void MeleeRings::ClearBody(unsigned int id)
{
    for (unsigned int i = 0; i < rings.size(); ++i)
    {
        Slot(i)->ClearBody(id);
    }
}

// From src/Game/0x007CBCA0_MeleeRings_BuildEdgeDistanceKeys.cpp
// FUNCTION: 0x007CBCA0
void MeleeRings::BuildEdgeDistanceKeys(FixedArray<std::pair<unsigned, float> > *keys, Math::Vector4f *point)
{
    keys->Resize(rings.InlineSize());
    unsigned count = keys->count;
    for (unsigned i = 0; i < count; ++i)
    {
        (i >= count ? s_emptyEdgeKey : keys->Data()[i]).first = i;
        float dist = Distance(point, Slot(i)->centre);
        float radius = Slot(i)->radius;
        (i >= keys->count ? s_emptyEdgeKey : keys->Data()[i]).second = dist - radius;
        count = keys->count;
    }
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

// From src/Game/0x007CC6E0_MeleeRings_GetBodiesInArc.cpp
// FUNCTION: 0x007CC6E0
void MeleeRings::GetBodiesInArc(void *out, float start, float end, unsigned ringIndex)
{
    if (rings.InlineSize() > ringIndex)
        Slot(ringIndex)->GetBodiesInArc((ECBase::ECDynArray<unsigned int> *)out, start, end);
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
        reinterpret_cast<std::vector<unsigned int> &>(rings).resize(extra + count); // one folded 4-byte-element body
    }
    for (unsigned int i = count; i < reinterpret_cast<std::vector<unsigned int> &>(rings).size(); ++i)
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

// From src/Game/0x007CC1A0_MeleeRings_NearestUsableRing.cpp
#include "MeleeRings.h"
#include <algorithm>

struct LodLess
{
    bool operator()(const std::pair<unsigned int, float> &a, const std::pair<unsigned int, float> &b) const
    {
        return a.second < b.second;
    }
};

__declspec(noinline) inline void Core::PointerArray::Free() throw()
{
    ::operator delete(data);
    data = 0;
    count = 0;
}

template <class T> FixedArray<T>::FixedArray(unsigned int n)
{
    data = 0;
    count = n;
    if (n > 0)
    {
        data = new T[n]();
    }
}

template <class T> void FixedArray<T>::Resize(unsigned int n)
{
    T *next = 0;
    if (n > 0)
    {
        next = new T[n]();
        unsigned int copy = count < n ? count : n;
        for (unsigned int i = 0; i < copy; ++i)
        {
            next[i] = static_cast<T *>(data)[i];
        }
    }
    delete[] static_cast<T *>(data);
    data = next;
    count = n;
}

float __stdcall MeleeRing::ArcLength(float start, float end)
{
    float d = end - start;
    if (end < start)
        d = (360.0 - start) + end;
    return d;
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
