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
// FUNCTION: 0x0067FCE0 std::vector<CCArea::StageEntry>::_Destroy
template class std::vector<CCArea::StageEntry >;
