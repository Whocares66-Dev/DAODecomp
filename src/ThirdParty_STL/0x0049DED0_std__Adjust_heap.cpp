// Isolate the algorithm header's unused pair implementation from AddInItem's pair declaration.
#define pair _Algorithm_pair
#include <algorithm>
#undef pair
#include "AddInItem.h"
struct AddInItemPriorityLess {
    bool operator()(AddInItem a, AddInItem b) const { return a.unk13C < b.unk13C; }
};
// FUNCTION: 0x0049DED0 std::_Adjust_heap<AddInItem*,int,AddInItem,AddInItemPriorityLess>
template void std::_Adjust_heap(AddInItem*, int, int, AddInItem, AddInItemPriorityLess);
