#include <map>
struct Value { int data[7]; };
// FUNCTION: 0x00483A20 std::_Tree<std::_Tmap_traits<int,Value>>::insert
template class std::map<int, Value>; template class std::_Tree<std::_Tmap_traits<int,Value,std::less<int>,std::allocator<std::pair<const int,Value> >,false> >;
