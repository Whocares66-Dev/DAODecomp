#include <map>
// Keep the verified header's fixed-layout wide string separate from the STL typedef.
#define wstring RoomBoundsWideString
#include "EC/RoomBounds.h"
#undef wstring
// FUNCTION: 0x005CFDF0 std::_Tree<std::_Tmap_traits<int,EC::RoomBounds>>::find
template class std::map<int, EC::RoomBounds>; template class std::_Tree<std::_Tmap_traits<int,EC::RoomBounds,std::less<int>,std::allocator<std::pair<const int,EC::RoomBounds> >,false> >;
