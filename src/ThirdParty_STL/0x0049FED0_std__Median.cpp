#include "AddInItem.h"
// Keep utility's pair declaration separate from the verified header's pair.
#define pair _Compiler_pair
#include <algorithm>
#undef pair

struct AddInItemPriorityLess { bool operator()(const AddInItem&, const AddInItem&) const; };
// FUNCTION: 0x0049FED0 std::_Median<AddInItem*,AddInItemPriorityLess>
template void std::_Median(AddInItem*, AddInItem*, AddInItem*, AddInItemPriorityLess);
