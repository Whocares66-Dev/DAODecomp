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

namespace CSAreaList { struct Entry { int d[18];   bool operator==(const Entry& o) const { return d[0] == o.d[0]; } bool operator<(const Entry& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x006FAE80 std::vector<CSAreaList::Entry>::_Ucopy
template class std::vector<CSAreaList::Entry >;
