#include <algorithm>
class FilteredGroupedItemView {
public:
    struct Entry {
        int data[34];
        Entry(const Entry&);
        ~Entry();
        Entry& operator=(const Entry&);
    };
};
// FUNCTION: 0x007F8C50 std::_Rotate<FilteredGroupedItemView::Entry*,int,FilteredGroupedItemView::Entry>
template void std::_Rotate(FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, int*, FilteredGroupedItemView::Entry*);
