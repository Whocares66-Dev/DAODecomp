#include <vector>

class FilteredGroupedItemView {
public:
    struct Entry {
        virtual void unk0();
        virtual void unk4();
        virtual void unk8();
        virtual void unkC();
        virtual ~Entry();
        char pad[0x84];
    };
};

// FUNCTION: 0x007F8EA0 std::vector<FilteredGroupedItemView::Entry>::_Tidy
template class std::vector<FilteredGroupedItemView::Entry>;
