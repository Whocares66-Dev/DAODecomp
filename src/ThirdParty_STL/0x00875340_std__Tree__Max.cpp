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

namespace Math { struct Vector3 { int d[3];   bool operator==(const Vector3& o) const { return d[0] == o.d[0]; } bool operator<(const Vector3& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x00875340 std::_Tree<std::_Tmap_traits<unsigned int,Math::Vector3>>::_Max
template class std::_Tree<std::_Tmap_traits<unsigned int,Math::Vector3,std::less<unsigned int >,std::allocator<std::pair<const unsigned int,Math::Vector3 > >,false > >;
