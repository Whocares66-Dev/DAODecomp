#include <algorithm>
class FilteredGroupedItemView {
public:
    struct Entry { int data[34]; };
    struct EntryNameLess { bool operator()(const Entry&, const Entry&); };
};
// FUNCTION: 0x007F9E90 std::_Insertion_sort<FilteredGroupedItemView::Entry*,FilteredGroupedItemView::EntryNameLess>
template void std::_Insertion_sort(FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, FilteredGroupedItemView::EntryNameLess);
