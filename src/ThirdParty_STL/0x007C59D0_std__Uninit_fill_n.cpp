#include <memory>

// Keep the verified header's layout declarations separate from VC8's STL.
#define std MapTrailHeaderStd
#include "MapTrail.h"
#undef std

// FUNCTION: 0x007C59D0 std::_Uninit_fill_n<MapTrail*,unsigned int,MapTrail>
template void std::_Uninit_fill_n<MapTrail*, unsigned int, MapTrail>(MapTrail*, unsigned int, const MapTrail&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
