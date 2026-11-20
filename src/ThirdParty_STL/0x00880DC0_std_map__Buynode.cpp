#include <map>
#include <string>
namespace InputMapper { struct KeyRecord { std::string text; int data[3]; bool operator==(const KeyRecord&) const { return true; } bool operator<(const KeyRecord&) const { return false; } }; }
// FUNCTION: 0x00880DC0 std::_Tree<std::_Tmap_traits<int,InputMapper::KeyRecord>>::_Buynode
template class std::map<int,InputMapper::KeyRecord>; template class std::_Tree<std::_Tmap_traits<int,InputMapper::KeyRecord,std::less<int>,std::allocator<std::pair<const int,InputMapper::KeyRecord> >,false> >;
