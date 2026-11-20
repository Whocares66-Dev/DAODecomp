#include <algorithm>
class FilteredGroupedItemView {
public:
    struct Entry { int data[34]; };
    struct EntryOrder { bool operator()(const Entry&, const Entry&) const; };
};
// FUNCTION: 0x007F9550 std::_Median
template void std::_Median(FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, FilteredGroupedItemView::EntryOrder);
