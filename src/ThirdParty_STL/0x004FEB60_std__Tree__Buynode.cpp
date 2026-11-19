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

namespace Math { struct VectorUA4f { int d[4];   bool operator==(const VectorUA4f& o) const { return d[0] == o.d[0]; } bool operator<(const VectorUA4f& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x004FEB60 std::_Tree<std::_Tmap_traits<unsigned int,Math::VectorUA4f>>::_Buynode
template class std::_Tree<std::_Tmap_traits<unsigned int,Math::VectorUA4f,std::less<unsigned int >,std::allocator<std::pair<const unsigned int,Math::VectorUA4f > >,false > >;
