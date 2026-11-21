#include <algorithm>
struct AddInItem { char pad[0x13c]; int priority; char rest[0x90]; AddInItem(const AddInItem&); ~AddInItem(); AddInItem& operator=(const AddInItem&); };
struct AddInItemPriorityLess { bool operator()(AddInItem a, AddInItem b) const { return a.priority < b.priority; } };
// FUNCTION: 0x004A2470 std::_Sort<AddInItem*,int,AddInItemPriorityLess>
template void std::_Sort(AddInItem*, AddInItem*, int, AddInItemPriorityLess);
