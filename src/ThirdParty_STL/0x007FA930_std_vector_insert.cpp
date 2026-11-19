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

namespace FilteredGroupedItemView { struct Entry { int d[34];   bool operator==(const Entry& o) const { return d[0] == o.d[0]; } bool operator<(const Entry& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x007FA930 std::vector<FilteredGroupedItemView::Entry>::insert
template class std::vector<FilteredGroupedItemView::Entry >;
