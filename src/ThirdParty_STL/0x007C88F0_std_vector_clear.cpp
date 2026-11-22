// Keep the compiler STL separate from the layout declarations in MapTrail.h.
#define std compiler_std
#include <vector>
#undef std
#include "MapTrail.h"

struct MapTrailArray : ECBase::ECDynArray<MapTrail> {
    void Clear(bool release);
};

// FUNCTION: 0x007C88F0
void MapTrailArray::Clear(bool release)
{
    compiler_std::vector<MapTrail>& v = *(compiler_std::vector<MapTrail>*)this;
    if (release) {
        v.erase(v.begin(), v.end());
        compiler_std::vector<MapTrail> tmp;
        tmp.swap(v);
    } else {
        if (!v.empty()) v.resize(0);
    }
}
