#include <vector>
// The verified header carries minimal STL declarations for engine sources.
// Keep those declarations separate from the compiler STL instantiated here.
#define std MapTrailHeaderStd
#include "MapTrail.h"
#undef std

// FUNCTION: 0x007C8610 std::vector<MapTrail>::resize
template class std::vector<MapTrail>;
