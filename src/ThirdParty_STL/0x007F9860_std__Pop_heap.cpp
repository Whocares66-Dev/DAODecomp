#include <vector>
#include <algorithm>

namespace FilteredGroupedItemView {
struct Entry {
	virtual ~Entry();
	Entry(const Entry& src);
	Entry& operator=(const Entry& src);
	int pad[0x21];
};
struct EntryNameLess {
	bool operator()(const Entry& a, const Entry& b) const;
};
}

// FUNCTION: 0x007F9860 std::_Pop_heap<FilteredGroupedItemView::Entry*,FilteredGroupedItemView::Entry,FilteredGroupedItemView::EntryNameLess>
template void std::_Pop_heap(FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry, FilteredGroupedItemView::EntryNameLess, int*);
