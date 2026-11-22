#include <vector>
#include "MapTrailPoint.h"

// The optimized null guard preserves parameter unwind metadata without
// emitting a destructor call on the normal path.
inline MapTrailPoint::~MapTrailPoint() { if (!this) throw 0; }

// FUNCTION: 0x0080DA90 std::vector<MapTrailPoint>::resize
template void std::vector<MapTrailPoint>::resize(unsigned int, MapTrailPoint);
