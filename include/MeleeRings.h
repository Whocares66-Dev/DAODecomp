#pragma once

#include <new>
#include <utility>
#include "MeleeRing.h"

class MeleeRings
{
  public:
    ECBase::ECDynArray<MeleeRing *> rings;
    static std::pair<unsigned, float> s_emptyEdgeKey;
    MeleeRings();
    ~MeleeRings();
    void DestroyRings();
    void Destroy(); // 0x007CCC20
    void ClearBody(unsigned);
    void BuildEdgeDistanceKeys(FixedArray<std::pair<unsigned, float> > *, const Math::Vector4f *);
    void ReleaseClaim(unsigned);
    void GetBodiesInArc(ECBase::ECDynArray<unsigned int> *, float, float, unsigned);
    void Clear(bool);
    MeleeRing *At(unsigned);
    MeleeRing *NearestUsableRing(const Math::Vector4f *);
    unsigned char ClaimNearest(Math::Vector4f *, unsigned int, unsigned int, Math::Vector4f *, float, float,
                               unsigned char);
    __forceinline MeleeRing *&Slot(unsigned i)
    {
        return rings[i];
    }
};
