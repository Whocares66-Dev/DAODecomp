#include <map>
struct Value { char data[28]; };
// FUNCTION: 0x00881D20 std::_Tree<std::_Tmap_traits<unsigned int,Value>>::insert
template class std::map<unsigned int, Value>;
template class std::_Tree<std::_Tmap_traits<unsigned int, Value, std::less<unsigned int>, std::allocator<std::pair<const unsigned int, Value> >, false> >;
