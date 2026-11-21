#include <algorithm>
#include "MapTrail.h"  // verified class header (tools/adopt.py)

template<> MapTrail* __cdecl std::_Copy_backward_opt<MapTrail*, MapTrail*, std::forward_iterator_tag>(MapTrail*, MapTrail*, MapTrail*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
// Copies MapTrail objects backward into the destination range.
// FUNCTION: 0x007C8190 std::_Copy_backward_opt
template MapTrail* __cdecl std::_Copy_backward_opt(MapTrail*, MapTrail*, MapTrail*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
