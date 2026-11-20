#include <map>
struct Value { int a, b; };
// FUNCTION: 0x007B4470 std::_Tree<std::_Tmap_traits<unsigned int,Value>>::find
template class std::_Tree<std::_Tmap_traits<unsigned int,Value,std::less<unsigned int>,std::allocator<std::pair<const unsigned int,Value> >,false> >;
