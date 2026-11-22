#include <algorithm>
namespace FilteredGroupedItemView {
class Entry { int data[34]; };
class EntryNameLess { public: bool operator()(const Entry&, const Entry&); };
}
namespace std {
template<> void swap<FilteredGroupedItemView::Entry>(FilteredGroupedItemView::Entry&, FilteredGroupedItemView::Entry&);
template<> void _Median<FilteredGroupedItemView::Entry*, FilteredGroupedItemView::EntryNameLess>(FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, FilteredGroupedItemView::EntryNameLess);
}
// FUNCTION: 0x007F9C90 std::_Unguarded_partition<FilteredGroupedItemView::Entry*,FilteredGroupedItemView::EntryNameLess>
template std::pair<FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*> std::_Unguarded_partition(FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, FilteredGroupedItemView::EntryNameLess);
