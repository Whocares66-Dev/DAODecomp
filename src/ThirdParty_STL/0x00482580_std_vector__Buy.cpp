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

namespace OnlineFeatures { struct Achievement { int d[73];   bool operator==(const Achievement& o) const { return d[0] == o.d[0]; } bool operator<(const Achievement& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x00482580 std::vector<OnlineFeatures::Achievement>::_Buy
template class std::vector<OnlineFeatures::Achievement >;
