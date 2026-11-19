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

namespace CCModule { struct AreaListEntry { int d[11];   bool operator==(const AreaListEntry& o) const { return d[0] == o.d[0]; } bool operator<(const AreaListEntry& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x00603DC0 std::vector<CCModule::AreaListEntry>::insert
template class std::vector<CCModule::AreaListEntry >;
