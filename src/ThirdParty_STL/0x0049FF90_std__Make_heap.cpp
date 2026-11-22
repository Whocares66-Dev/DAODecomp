#include <algorithm>
// Isolate the header's legacy pair stand-in from the VC8 utility definition.
#define pair AddInItemHeaderPair
#include "AddInItem.h"  // verified class header (tools/adopt.py)
#undef pair
struct AddInItemPriorityLess { bool operator()(AddInItem a, AddInItem b) const; };
// FUNCTION: 0x0049FF90 std::_Make_heap<AddInItem*,int,AddInItem,AddInItemPriorityLess>
template void std::_Make_heap(AddInItem*, AddInItem*, AddInItemPriorityLess, int*, AddInItem*);
