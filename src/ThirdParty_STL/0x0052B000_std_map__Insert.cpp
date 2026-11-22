#include <map>
struct Value { int a, b, c, d; };
// FUNCTION: 0x0052B000 std::_Tree<std::_Tmap_traits<int,Value>>::_Insert
template class std::map<int, Value>;
template class std::_Tree<std::_Tmap_traits<int,Value,std::less<int>,std::allocator<std::pair<const int,Value> >,false> >;
