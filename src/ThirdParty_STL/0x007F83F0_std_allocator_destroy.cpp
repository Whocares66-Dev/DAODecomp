#include <memory>

class FilteredGroupedItemView {
public:
    class Entry {
    public:
        virtual void unk00();
        virtual void unk04();
        virtual void unk08();
        virtual void unk0C();
        virtual ~Entry();
    };
};

// FUNCTION: 0x007F83F0 std::allocator<FilteredGroupedItemView::Entry>::destroy
template class std::allocator<FilteredGroupedItemView::Entry>;
