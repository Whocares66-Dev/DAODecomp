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

namespace SmartData { struct Resource { std::wstring w; int d[9];  ~Resource(); bool operator==(const Resource& o) const { return d[0] == o.d[0]; } bool operator<(const Resource& o) const { return d[0] < o.d[0]; } }; Resource::~Resource() {} }
// FUNCTION: 0x004CD650 std::vector<SmartData::Resource>::_Destroy
template class std::vector<SmartData::Resource >;

