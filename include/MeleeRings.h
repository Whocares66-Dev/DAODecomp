#pragma once
#include <utility>
#include "ECBase/ECDynArray.h"
// The creature's melee rings (CCCreature +0xB44, 0x10 bytes): the rings in a dynamic array. A file that calls a ring's
// members includes MeleeRing.h after this header.
class MeleeRing;
template<class T> class FixedArray;
struct Vec4f;
class MeleeRings { public:
    ECBase::ECDynArray<MeleeRing*> rings;
    static std::pair<unsigned,float> s_emptyEdgeKey;
    MeleeRings(); ~MeleeRings(); void DestroyRings();
    void ClearBody(unsigned); void BuildEdgeDistanceKeys(FixedArray<std::pair<unsigned,float> >*,Vec4f*);
    void ReleaseClaim(unsigned); void GetBodiesInArc(void*,float,float,unsigned); void Clear(bool);
    MeleeRing* At(unsigned);
};
