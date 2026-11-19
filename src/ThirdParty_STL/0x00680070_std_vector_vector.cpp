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

namespace CCArea { struct StageEntry { std::vector<int> v;  ~StageEntry() {} bool operator==(const StageEntry& o) const { return true; } bool operator<(const StageEntry& o) const { return false; } };  }
// FUNCTION: 0x00680070 std::vector<CCArea::StageEntry>::~vector
template class std::vector<CCArea::StageEntry >;
