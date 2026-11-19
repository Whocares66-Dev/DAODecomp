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

namespace Online { struct DatedRecord { virtual void vf() {} int d[26];  ~DatedRecord() {} bool operator==(const DatedRecord& o) const { return d[0] == o.d[0]; } bool operator<(const DatedRecord& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x0048C9D0 std::vector<Online::DatedRecord>::~vector
template class std::vector<Online::DatedRecord >;
