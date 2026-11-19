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
// FUNCTION: 0x007F9440 std::copy<FilteredGroupedItemView::Entry*>
void* g_0_0 = (void*)(FilteredGroupedItemView::Entry*(*)(FilteredGroupedItemView::Entry*,FilteredGroupedItemView::Entry*,FilteredGroupedItemView::Entry*))&std::copy<FilteredGroupedItemView::Entry*,FilteredGroupedItemView::Entry* >;
void* g_0_1 = (void*)(FilteredGroupedItemView::Entry*(*)(FilteredGroupedItemView::Entry*,FilteredGroupedItemView::Entry*,FilteredGroupedItemView::Entry*))&stdext::unchecked_copy<FilteredGroupedItemView::Entry*,FilteredGroupedItemView::Entry* >;
