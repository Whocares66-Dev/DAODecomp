#include <algorithm>
class FilteredGroupedItemView {
public:
    struct Entry {
        int data[34];
        ~Entry();
        Entry& operator=(const Entry&);
    };
    struct EntryNameLess {
        bool operator()(const Entry&, const Entry&);
    };
};
// FUNCTION: 0x007F9230 std::_Push_heap<FilteredGroupedItemView::Entry*,int,FilteredGroupedItemView::Entry,FilteredGroupedItemView::EntryNameLess>
template void std::_Push_heap(FilteredGroupedItemView::Entry*, int, int, FilteredGroupedItemView::Entry, FilteredGroupedItemView::EntryNameLess);
