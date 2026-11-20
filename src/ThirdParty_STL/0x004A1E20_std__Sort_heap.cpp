#include <algorithm>
class AddInItem {
public:
    char pad[0x1d0];
    AddInItem(const AddInItem&);
    AddInItem& operator=(const AddInItem&);
    ~AddInItem();
};
class AddInItemPriorityLess {
public:
    bool operator()(AddInItem, AddInItem) const;
};
// FUNCTION: 0x004A1E20 std::_Sort_heap<AddInItem*,AddInItemPriorityLess>
template void std::_Sort_heap(AddInItem*, AddInItem*, AddInItemPriorityLess);
