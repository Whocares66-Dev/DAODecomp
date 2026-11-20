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
// FUNCTION: 0x0049E080 std::_Pop_heap
template void std::_Pop_heap(AddInItem*, AddInItem*, AddInItem*, AddInItem, AddInItemPriorityLess, int*);
