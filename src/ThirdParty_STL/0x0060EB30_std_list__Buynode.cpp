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

namespace GUI { struct SharedMapEntry { std::vector<int> v; int d[6];   bool operator==(const SharedMapEntry& o) const { return d[0] == o.d[0]; } bool operator<(const SharedMapEntry& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x0060EB30 std::list<GUI::SharedMapEntry>::_Buynode
template class std::list<GUI::SharedMapEntry >;
