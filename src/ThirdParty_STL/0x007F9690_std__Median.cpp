#include <algorithm>
namespace FilteredGroupedItemView {
class Entry { int data[34]; };
class EntryNameLess { public: bool operator()(const Entry&, const Entry&); };
}
namespace std { template<> void swap<FilteredGroupedItemView::Entry>(FilteredGroupedItemView::Entry&, FilteredGroupedItemView::Entry&); }
// FUNCTION: 0x007F9690 std::_Median<FilteredGroupedItemView::Entry*,FilteredGroupedItemView::EntryNameLess>
template void std::_Median(FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, FilteredGroupedItemView::EntryNameLess);
