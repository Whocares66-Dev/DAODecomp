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
// FUNCTION: 0x007FA080 std::_Sort_heap
template void std::_Sort_heap(FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, FilteredGroupedItemView::EntryOrder);
