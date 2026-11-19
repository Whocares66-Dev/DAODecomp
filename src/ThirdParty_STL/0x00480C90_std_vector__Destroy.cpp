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

namespace OnlineFeatures { struct Achievement { std::wstring w; int d[66];  ~Achievement(); bool operator==(const Achievement& o) const { return d[0] == o.d[0]; } bool operator<(const Achievement& o) const { return d[0] < o.d[0]; } }; Achievement::~Achievement() {} }
// FUNCTION: 0x00480C90 std::vector<OnlineFeatures::Achievement>::_Destroy
template class std::vector<OnlineFeatures::Achievement >;
