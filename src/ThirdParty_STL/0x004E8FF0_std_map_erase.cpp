#include <map>
#include <vector>
struct Elem14 { int a,b,c,d,e; };
template<> std::vector<Elem14>::~vector();
// FUNCTION: 0x004E8FF0 std::_Tree<std::_Tmap_traits<unsigned int,std::vector<Elem14>>>::erase
template class std::_Tree<std::_Tmap_traits<unsigned int,std::vector<Elem14>,std::less<unsigned int>,std::allocator<std::pair<const unsigned int,std::vector<Elem14> > >,false> >;

