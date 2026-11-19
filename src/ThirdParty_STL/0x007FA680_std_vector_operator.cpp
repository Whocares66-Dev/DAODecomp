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

namespace FilteredGroupedItemView { struct Entry { std::wstring w; int d[27];  ~Entry(); bool operator==(const Entry& o) const { return d[0] == o.d[0]; } bool operator<(const Entry& o) const { return d[0] < o.d[0]; } }; Entry::~Entry() {} }
// FUNCTION: 0x007FA680 std::vector<FilteredGroupedItemView::Entry>::operator=
template class std::vector<FilteredGroupedItemView::Entry >;
