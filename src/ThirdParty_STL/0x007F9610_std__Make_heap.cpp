#include <algorithm>
class FilteredGroupedItemView {
public:
    class Entry {
    public:
        int unk0[34];
        Entry(const Entry&);
        Entry& operator=(const Entry&);
        ~Entry();
    };
};
struct EntryOrder {
    int unk0;
    bool operator()(const FilteredGroupedItemView::Entry& a, const FilteredGroupedItemView::Entry& b) const;
};
// FUNCTION: 0x007F9610 std::_Make_heap<FilteredGroupedItemView::Entry*,int,FilteredGroupedItemView::Entry,FilteredGroupedItemView::EntryOrder>
template void std::_Make_heap<FilteredGroupedItemView::Entry*, int, FilteredGroupedItemView::Entry, EntryOrder>(FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, EntryOrder, int*, FilteredGroupedItemView::Entry*);
