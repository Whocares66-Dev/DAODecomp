#include <map>
struct Value { int a,b,c,d; };
// FUNCTION: 0x007E0990 std::_Tree<std::_Tmap_traits<unsigned int,Value>>::insert
template class std::map<unsigned int, Value>;
template class std::_Tree<std::_Tmap_traits<unsigned int, Value, std::less<unsigned int>, std::allocator<std::pair<const unsigned int, Value> >, false> >;
