#include <map>
namespace EC { struct RoomBounds { char data[0x34]; }; }
// FUNCTION: 0x005CFDF0 std::_Tree<std::_Tmap_traits<int,EC::RoomBounds>>::find
template class std::map<int, EC::RoomBounds>; template class std::_Tree<std::_Tmap_traits<int,EC::RoomBounds,std::less<int>,std::allocator<std::pair<const int,EC::RoomBounds> >,false> >;
