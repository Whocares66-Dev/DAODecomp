#include <algorithm>
class FilteredGroupedItemView {
public:
    struct Entry { int data[34]; };
    struct EntryKeyLess { int unk0; bool operator()(const Entry&, const Entry&) const; };
};
// FUNCTION: 0x007FA9E0 std::_Sort<FilteredGroupedItemView::Entry *,int,FilteredGroupedItemView::EntryKeyLess>
template void std::_Sort(FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, int, FilteredGroupedItemView::EntryKeyLess);
