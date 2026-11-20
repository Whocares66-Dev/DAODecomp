#include <algorithm>
struct AddInItem { char data[0x1d0]; };
struct AddInItemPriorityLess { bool operator()(const AddInItem&, const AddInItem&) const; };
// FUNCTION: 0x0049FED0 std::_Median<AddInItem*,AddInItemPriorityLess>
template void std::_Median(AddInItem*, AddInItem*, AddInItem*, AddInItemPriorityLess);
