#include "VC8VectorAccess.h"
#include <vector>
#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
void __cdecl _invalid_parameter_noinfo();

class Physics {
public:
    std::vector<NxSweepQueryHit> hits;
    void GetSweepQueryHitRange(NxSweepQueryHit** begin, NxSweepQueryHit** end);
};
// FUNCTION: 0x008230E0
void Physics::GetSweepQueryHitRange(NxSweepQueryHit** begin, NxSweepQueryHit** end) {
    if (hits.size()) {
        *begin = &hits.front();
        *end = &hits.back() + 1;
    } else {
        *begin = 0;
        *end = 0;
    }
}
