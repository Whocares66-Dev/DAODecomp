// Keep MapTrail's abbreviated library types separate from the VC8 STL
// implementation needed to instantiate this vector member.
#define std MapTrailHeaderStd
#include "MapTrail.h"
#undef std
#include <vector>

// FUNCTION: 0x007C8730 std::vector<MapTrail>::insert
template class std::vector<MapTrail>;
