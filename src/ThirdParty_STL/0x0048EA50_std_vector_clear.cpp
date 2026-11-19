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

namespace Online { struct DatedRecord { int d[27];   bool operator==(const DatedRecord& o) const { return d[0] == o.d[0]; } bool operator<(const DatedRecord& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x0048EA50 std::vector<Online::DatedRecord>::clear
template class std::vector<Online::DatedRecord >;
