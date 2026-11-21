#include <algorithm>
class FilteredGroupedItemView {
public:
    class Entry {
        int data[34];
    public:
        Entry(const Entry&);
        ~Entry();
        Entry& operator=(const Entry&);
    };
    class EntryNameLess {
    public:
        __declspec(noalias) bool operator()(const Entry&, const Entry&);
    };
};
// FUNCTION: 0x007F9750 std::_Adjust_heap
 template void std::_Adjust_heap(FilteredGroupedItemView::Entry*, int, int, FilteredGroupedItemView::Entry, FilteredGroupedItemView::EntryNameLess);
