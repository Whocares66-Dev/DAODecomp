// Candidate for 0x007C7330 std::fill<MapTrail*,MapTrail>. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

#pragma inline_depth(0)
#include <algorithm>
#include "MapTrail.h"  // verified class header (tools/adopt.py)



namespace std {
// The VC8 fill() wrapper calls _Fill, which the game's build had inlined into fill itself.
// FUNCTION: 0x007C7330 std::fill<MapTrail*,MapTrail>
template<> void fill<MapTrail*, MapTrail>(MapTrail* first, MapTrail* last, const MapTrail& value)
{
    for (; first != last; ++first) {
        first->primaryPinTag = value.primaryPinTag;
        first->secondPinTag = value.secondPinTag;
        first->points = value.points;
    }
}
}
