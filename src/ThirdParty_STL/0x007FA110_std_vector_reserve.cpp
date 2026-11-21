#include <vector>
class FilteredGroupedItemView {
public:
    class Entry {
    public:
        virtual void vf00();
        virtual void vf04();
        virtual void vf08();
        virtual void vf0C();
        virtual ~Entry();
        int unk4[33];
        bool operator==(const Entry&) const;
        bool operator<(const Entry&) const;
    };
};
// FUNCTION: 0x007FA110 std::vector<FilteredGroupedItemView::Entry>::reserve
template class std::vector<FilteredGroupedItemView::Entry>;

