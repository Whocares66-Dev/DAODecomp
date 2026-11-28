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

__declspec(noinline) inline void MeleeRings::BuildEdgeDistanceKeys(FixedArray<std::pair<unsigned, float> > *keys,
                                                                   Math::Vector4f *point)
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
