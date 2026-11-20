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

namespace CTlkTable { struct TlkEntry { int d[3];   bool operator==(const TlkEntry& o) const { return d[0] == o.d[0]; } bool operator<(const TlkEntry& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x00A47F20 std::vector<?>::push_back
template class std::vector<CTlkTable::TlkEntry >;
