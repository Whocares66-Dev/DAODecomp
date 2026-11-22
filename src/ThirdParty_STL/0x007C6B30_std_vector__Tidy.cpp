// Keep the verified header's ABI declarations separate from the MSVC STL.
#define std MapTrailABI
#include "MapTrail.h"
#undef std
#include <vector>

// FUNCTION: 0x007C6B30 std::vector<MapTrail>::_Tidy
template class std::vector<MapTrail>;
