#include <algorithm>
struct AddInItem { char data[0x1d0]; AddInItem(const AddInItem&); ~AddInItem(); };
struct AddInItemPriorityLess { bool operator()(AddInItem a, AddInItem b) const; };
// FUNCTION: 0x0049FF90 std::_Make_heap<AddInItem*,int,AddInItem,AddInItemPriorityLess>
template void std::_Make_heap(AddInItem*, AddInItem*, AddInItemPriorityLess, int*, AddInItem*);
