#include "ECBase/ECString.h"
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

// FUNCTION: 0x006F4B60 std::_Tree<std::_Tmap_traits<ECBase::ECString,int>>::erase
typedef std::_Tree<std::_Tmap_traits<ECBase::ECString,int,std::less<ECBase::ECString >,std::allocator<std::pair<const ECBase::ECString,int > >,false > > StringTree;
template StringTree::iterator StringTree::erase(StringTree::iterator, StringTree::iterator);
