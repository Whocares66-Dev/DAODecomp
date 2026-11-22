#include <map>
struct Value { unsigned int a, b; };
// FUNCTION: 0x007BD2D0 std::_Tree<std::_Tmap_traits<unsigned int,Value>>::_Insert
template class std::map<unsigned int, Value>;
template class std::_Tree<std::_Tmap_traits<unsigned int,Value,std::less<unsigned int>,std::allocator<std::pair<const unsigned int,Value> >,false> >;
