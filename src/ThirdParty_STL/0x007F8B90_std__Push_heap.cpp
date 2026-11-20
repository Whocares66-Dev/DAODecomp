#include <algorithm>
namespace FilteredGroupedItemView {
class Entry {
public:
    int data[34];
    ~Entry();
    Entry& operator=(const Entry&);
};
class EntryOrder {
public:
    bool operator()(const Entry&, const Entry&) const;
};
}
// FUNCTION: 0x007F8B90 std::_Push_heap<FilteredGroupedItemView::Entry*,int,FilteredGroupedItemView::Entry,FilteredGroupedItemView::EntryOrder>
template void std::_Push_heap(FilteredGroupedItemView::Entry*, int, int, FilteredGroupedItemView::Entry, FilteredGroupedItemView::EntryOrder);
