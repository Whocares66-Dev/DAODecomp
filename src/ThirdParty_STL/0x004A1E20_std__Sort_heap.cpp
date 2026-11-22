// Keep VC8 utility's pair implementation separate from the verified header's declaration.
#define pair _Compiler_pair
#include <algorithm>
#undef pair
#include "AddInItem.h"
class AddInItemPriorityLess {
public:
    bool operator()(AddInItem, AddInItem) const;
};
// FUNCTION: 0x004A1E20 std::_Sort_heap<AddInItem*,AddInItemPriorityLess>
template void std::_Sort_heap(AddInItem*, AddInItem*, AddInItemPriorityLess);
