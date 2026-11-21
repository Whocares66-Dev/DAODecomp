#include <algorithm>
namespace FilteredGroupedItemView {
struct Entry { int data[34]; };
struct EntryOrder { bool operator()(const Entry&, const Entry&) const; };
}
// FUNCTION: 0x007F9BD0 std::_Insertion_sort<FilteredGroupedItemView::Entry*,FilteredGroupedItemView::EntryOrder>
template void std::_Insertion_sort(FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, FilteredGroupedItemView::EntryOrder);
