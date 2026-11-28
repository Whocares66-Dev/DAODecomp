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
