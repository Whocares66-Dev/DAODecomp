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

namespace CCModule { struct AreaListEntry { std::wstring w; int d[4];  ~AreaListEntry(); bool operator==(const AreaListEntry& o) const { return d[0] == o.d[0]; } bool operator<(const AreaListEntry& o) const { return d[0] < o.d[0]; } }; AreaListEntry::~AreaListEntry() {} }
// FUNCTION: 0x006038A0 std::vector<CCModule::AreaListEntry>::_Tidy
template class std::vector<CCModule::AreaListEntry >;
