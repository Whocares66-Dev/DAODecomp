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

namespace ECBase { struct ECString { int d[1];   bool operator==(const ECString& o) const { return d[0] == o.d[0]; } bool operator<(const ECString& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x006F4B60 std::_Tree<std::_Tmap_traits<ECBase::ECString,int>>::erase
template class std::map<ECBase::ECString,int >; template class std::_Tree<std::_Tmap_traits<ECBase::ECString,int,std::less<ECBase::ECString >,std::allocator<std::pair<const ECBase::ECString,int > >,false > >;
