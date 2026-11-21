#include <vector>
class FilteredGroupedItemView {
public:
    struct Entry {
        int data[34];
        ~Entry();
    };
};
// FUNCTION: 0x007FA810 std::vector<FilteredGroupedItemView::Entry>::resize
template class std::vector<FilteredGroupedItemView::Entry>;
