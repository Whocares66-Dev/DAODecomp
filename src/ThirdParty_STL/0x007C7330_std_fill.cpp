// Candidate for 0x007C7330 std::fill<MapTrail*,MapTrail>. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

#pragma inline_depth(0)
#include <algorithm>
#include <string>
#include <vector>
#include "MapTrailPoint.h"  // verified class header (tools/adopt.py)



struct MapTrail {
    int unk0;
    std::wstring name;
    std::wstring tag;
    std::vector<MapTrailPoint> points;
};

namespace std {
// The VC8 fill() wrapper calls _Fill, which the game's build had inlined into fill itself.
// FUNCTION: 0x007C7330 std::fill<MapTrail*,MapTrail>
template<> void fill<MapTrail*, MapTrail>(MapTrail* first, MapTrail* last, const MapTrail& value)
{
    for (; first != last; ++first) {
        first->name = value.name;
        first->tag = value.tag;
        first->points = value.points;
    }
}
}
