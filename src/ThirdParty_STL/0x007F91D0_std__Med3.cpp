#include <algorithm>
namespace FilteredGroupedItemView {
class Entry { int data; };
class EntryNameLess { public: bool operator()(const Entry&, const Entry&); };
}
namespace std { template<> void swap<FilteredGroupedItemView::Entry>(FilteredGroupedItemView::Entry&, FilteredGroupedItemView::Entry&); }
// FUNCTION: 0x007F91D0 std::_Med3<FilteredGroupedItemView::Entry*,FilteredGroupedItemView::EntryNameLess>
template void std::_Med3(FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, FilteredGroupedItemView::EntryNameLess);
