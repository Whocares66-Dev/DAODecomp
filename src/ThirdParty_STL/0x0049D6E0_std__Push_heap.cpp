#include <algorithm>
struct AddInItem {
    char pad[0x13c];
    int priority;
    char rest[0x90];
    AddInItem(const AddInItem&);
    ~AddInItem();
    AddInItem& operator=(const AddInItem&);
};
struct AddInItemPriorityLess {
    bool operator()(AddInItem a, AddInItem b) const { return a.priority < b.priority; }
};
// FUNCTION: 0x0049D6E0 std::_Push_heap<AddInItem*,int,AddInItem,AddInItemPriorityLess>
template void std::_Push_heap(AddInItem*, int, int, AddInItem, AddInItemPriorityLess);
