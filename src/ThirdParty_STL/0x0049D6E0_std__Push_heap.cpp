#include "AddInItem.h"
#define pair _Compiler_pair
#include <algorithm>
#undef pair

struct AddInItemPriorityLess {
    bool operator()(AddInItem a, AddInItem b) const { return a.unk13C < b.unk13C; }
};
// FUNCTION: 0x0049D6E0 std::_Push_heap<AddInItem*,int,AddInItem,AddInItemPriorityLess>
template void std::_Push_heap(AddInItem*, int, int, AddInItem, AddInItemPriorityLess);
