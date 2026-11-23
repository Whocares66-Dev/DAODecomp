#pragma once
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
#include <xutility>
void operator delete(void*) throw();
void* operator new(size_t);
void* operator_new(unsigned int);
#include "MeleeRing.h"
struct TemporaryRings {
    void* unk0; MeleeRing** first; MeleeRing** last; MeleeRing** end;
    TemporaryRings(unsigned n=0) : first(0), last(0), end(0) { if (n) first=(MeleeRing**)operator new(n*sizeof(MeleeRing*)); }
    ~TemporaryRings() throw() { if (first) operator delete(first); }
    TemporaryRings(const TemporaryRings&); TemporaryRings& operator=(const TemporaryRings&);
    bool equal(const TemporaryRings&) const { return true; }
    void swap(TemporaryRings& other) { if (equal(other)) { std::swap(first,other.first); std::swap(last,other.last); std::swap(end,other.end); } else { TemporaryRings tmp(*this); *this=other; other=tmp; } }
};
class MeleeRings { public:
    std::vector<MeleeRing*> rings;
    static std::pair<unsigned,float> s_emptyEdgeKey;
    MeleeRings(); ~MeleeRings(); void DestroyRings();
    void ClearBody(unsigned); void BuildEdgeDistanceKeys(FixedArray<std::pair<unsigned,float> >*,Vec4f*);
    void ReleaseClaim(unsigned); void GetBodiesInArc(void*,float,float,unsigned); void Clear(bool);
    MeleeRing* At(unsigned);
    MeleeRing* NearestUsableRing(unsigned int*);
    unsigned char ClaimNearest(void*, unsigned int, void*, void*, float, float, unsigned char);
    __forceinline MeleeRing*& Slot(unsigned i) { if (i < rings._Size()) return rings[i]; return ECBase::ECDynArray<MeleeRing*>::s_default; }
};



