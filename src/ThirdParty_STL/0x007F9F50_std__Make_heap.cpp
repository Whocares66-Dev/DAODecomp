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
    struct EntryNameLess {
        int unk0;
        bool operator()(const Entry&, const Entry&) const;
    };
};
// FUNCTION: 0x007F9F50 std::_Make_heap<FilteredGroupedItemView::Entry*,int,FilteredGroupedItemView::Entry,FilteredGroupedItemView::EntryNameLess>
template void std::_Make_heap<FilteredGroupedItemView::Entry*, int, FilteredGroupedItemView::Entry, FilteredGroupedItemView::EntryNameLess>(FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, FilteredGroupedItemView::EntryNameLess, int*, FilteredGroupedItemView::Entry*);
