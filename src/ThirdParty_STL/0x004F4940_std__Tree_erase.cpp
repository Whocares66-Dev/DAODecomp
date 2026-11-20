#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

struct Floaty;
// FUNCTION: 0x004F4940 std::_Tree<std::_Tmap_traits<unsigned int,Floaty*>>::erase
template class std::map<unsigned int,Floaty* >; template class std::_Tree<std::_Tmap_traits<unsigned int,Floaty*,std::less<unsigned int >,std::allocator<std::pair<const unsigned int,Floaty* > >,false > >;
