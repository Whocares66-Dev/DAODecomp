#include <map>
class InputMapper { public: struct KeyRecord { char data[40]; }; };
// FUNCTION: 0x00880F10 std::_Tree<std::_Tmap_traits<int,InputMapper::KeyRecord>>::find
template class std::map<int,InputMapper::KeyRecord>; template class std::_Tree<std::_Tmap_traits<int,InputMapper::KeyRecord,std::less<int>,std::allocator<std::pair<const int,InputMapper::KeyRecord> >,false> >;
