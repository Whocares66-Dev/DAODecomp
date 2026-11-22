#include <algorithm>
class FilteredGroupedItemView {
public:
    struct Entry { int data[34]; };
    struct EntryOrder { bool operator()(const Entry&, const Entry&) const; };
};
namespace std {
template<> void swap<FilteredGroupedItemView::Entry>(FilteredGroupedItemView::Entry&, FilteredGroupedItemView::Entry&);
template<> void _Median<FilteredGroupedItemView::Entry*, FilteredGroupedItemView::EntryOrder>(FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, FilteredGroupedItemView::EntryOrder);
}
// FUNCTION: 0x007F99D0 std::_Unguarded_partition<FilteredGroupedItemView::Entry*,FilteredGroupedItemView::EntryOrder>
template std::pair<FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*> std::_Unguarded_partition(FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, FilteredGroupedItemView::EntryOrder);
