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
// FUNCTION: 0x007F8B00 std::swap<FilteredGroupedItemView::Entry>
template void std::swap<FilteredGroupedItemView::Entry>(FilteredGroupedItemView::Entry&, FilteredGroupedItemView::Entry&);
