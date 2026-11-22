#include <map>
struct Value { unsigned int a, b; };
// FUNCTION: 0x007A7C00 std::_Tree<std::_Tmap_traits<unsigned int,Value>>::erase
template class std::map<unsigned int,Value>; template class std::_Tree<std::_Tmap_traits<unsigned int,Value,std::less<unsigned int>,std::allocator<std::pair<const unsigned int,Value> >,false> >;
