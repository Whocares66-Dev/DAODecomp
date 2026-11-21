#include <algorithm>
struct AddInItem {
    char pad[0x13c]; int priority; char rest[0x90];
    AddInItem(const AddInItem&);
    ~AddInItem();
    AddInItem& operator=(const AddInItem&);
};
struct AddInItemPriorityLess {
    bool operator()(AddInItem a, AddInItem b) const { return a.priority < b.priority; }
};
// FUNCTION: 0x004A0E50 std::_Insertion_sort<AddInItem*,AddInItemPriorityLess>
void (*force_it)(AddInItem*, AddInItem*, AddInItemPriorityLess) = &std::_Insertion_sort<AddInItem*, AddInItemPriorityLess>;
