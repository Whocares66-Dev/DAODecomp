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
// FUNCTION: 0x007FABE0 std::_Sort<FilteredGroupedItemView::Entry *,int,FilteredGroupedItemView::EntryNameLess>
template void std::_Sort(FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, int, FilteredGroupedItemView::EntryNameLess);
