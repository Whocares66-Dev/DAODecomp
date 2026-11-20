#include <map>
struct Value { int data[3]; };
// FUNCTION: 0x0062EEC0 std::_Tree<std::_Tmap_traits<unsigned int,Value>>::_Min
template class std::_Tree<std::_Tmap_traits<unsigned int,Value,std::less<unsigned int>,std::allocator<std::pair<const unsigned int,Value> >,false> >;
