#include "AddInItem.h"
// Keep the compiler's pair implementation separate from the class header's pair.
#define pair _Compiler_pair
#include <algorithm>
#undef pair
struct AddInItemPriorityLess { bool operator()(AddInItem a, AddInItem b) const { return a.unk13C < b.unk13C; } };
// FUNCTION: 0x004A2470 std::_Sort<AddInItem*,int,AddInItemPriorityLess>
template void std::_Sort(AddInItem*, AddInItem*, int, AddInItemPriorityLess);
