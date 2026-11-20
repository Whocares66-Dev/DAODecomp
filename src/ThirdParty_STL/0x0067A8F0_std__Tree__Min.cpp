#include <map>
struct Elem { int d[5]; bool operator<(const Elem& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x0067A8F0 std::_Tree<std::_Tmap_traits<unsigned int,Elem>>::_Min
template class std::_Tree<std::_Tmap_traits<unsigned int,Elem,std::less<unsigned int>,std::allocator<std::pair<const unsigned int,Elem> >,false> >;
