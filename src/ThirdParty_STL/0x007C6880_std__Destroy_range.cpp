#include "MapTrail.h"

namespace std {
template<> struct vector<MapTrail> : ECBase::ECDynArray<MapTrail> {
    void _Destroy(MapTrail* first, MapTrail* last);
};
}

// FUNCTION: 0x007C6880 std::vector<MapTrail>::_Destroy
void std::vector<MapTrail>::_Destroy(MapTrail* first, MapTrail* last)
{
    for (; first != last; ++first)
        first->~MapTrail();
}
