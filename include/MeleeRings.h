#pragma once

#include <new>
#include "MeleeRing.h"

class MeleeRings
{
  public:
    ECBase::ECDynArray<MeleeRing *> rings;
    // FixedArray zeroes each eight-byte key as plain data (0x007CADD0, 0x007CB370).
    struct EdgeDistanceKey
    {
        unsigned int first; // +0x0 ring index
        float second;       // +0x4 signed distance from the edge
    };
    static EdgeDistanceKey s_emptyEdgeKey;
    MeleeRings();
    ~MeleeRings();
    void DestroyRings();
    void Destroy(); // 0x007CCC20
    void ClearBody(unsigned);
    void BuildEdgeDistanceKeys(FixedArray<EdgeDistanceKey> *, const Math::Vector4f *);
    void ReleaseClaim(unsigned);
    void GetBodiesInArc(ECBase::ECDynArray<unsigned int> *, float, float, unsigned);
    void Clear(bool);
    MeleeRing *At(unsigned);
    MeleeRing *NearestUsableRing(const Math::Vector4f *);
    unsigned char ClaimNearest(Math::Vector4f *, unsigned int, unsigned int, Math::Vector4f *, float, float, bool);
    __forceinline MeleeRing *&Slot(unsigned i)
    {
        return rings[i];
    }
};
