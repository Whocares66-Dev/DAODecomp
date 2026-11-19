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

// FUNCTION: 0x0062AAF0 std::_Tree<std::_Tmap_traits<int,void*>>::find
template class std::map<int,void* >; template class std::_Tree<std::_Tmap_traits<int,void*,std::less<int >,std::allocator<std::pair<const int,void* > >,false > >;
