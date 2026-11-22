// Keep the library implementation separate from the recovered standard types.
#define std msvc_std
#define push_back __forceinline push_back
#include <vector>
#undef push_back
#undef std
#include "MapTrail.h"

namespace {
struct VectorElementStorage { int words[sizeof(MapTrail) / sizeof(int)]; };
}

// FUNCTION: 0x007C87E0 std::vector<MapTrail>::push_back
template<> void std::vector<MapTrail>::push_back(const MapTrail& value)
{
    reinterpret_cast<msvc_std::vector<VectorElementStorage>*>(this)->push_back(
        reinterpret_cast<const VectorElementStorage&>(value));
}

