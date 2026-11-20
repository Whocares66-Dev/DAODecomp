#include <algorithm>
namespace FilteredGroupedItemView {
struct Entry {
    int unk0[34];
    Entry(const Entry&);
    ~Entry();
    Entry& operator=(const Entry&);
};
struct EntryOrder { bool operator()(const Entry&, const Entry&) const; };
}
// FUNCTION: 0x007F92F0 std::_Pop_heap
template void std::_Pop_heap(FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry, FilteredGroupedItemView::EntryOrder, int*);
