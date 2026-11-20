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

namespace Online { struct DatedRecord { int d[37];   bool operator==(const DatedRecord& o) const { return d[0] == o.d[0]; } bool operator<(const DatedRecord& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x00482530 std::vector<Online::DatedRecord>::_Buy
template class std::vector<Online::DatedRecord >;
