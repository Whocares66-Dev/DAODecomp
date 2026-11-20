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

// FUNCTION: 0x00842060 std::_Tree<std::_Tmap_traits<int,int>>::_Insert
template class std::map<int,int >; template class std::_Tree<std::_Tmap_traits<int,int,std::less<int >,std::allocator<std::pair<const int,int > >,false > >;
