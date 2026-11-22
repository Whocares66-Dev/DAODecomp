#include "AddInItem.h"  // verified class header (tools/adopt.py)
// Keep the compiler's constructor-bearing pair separate from the header's pair.
#define pair _Compiler_pair
#include <algorithm>
#undef pair
struct AddInItemPriorityLess {
    bool operator()(AddInItem a, AddInItem b) const { return a.unk13C < b.unk13C; }
};
namespace std { template<> void iter_swap<AddInItem*, AddInItem*>(AddInItem*, AddInItem*); }
// FUNCTION: 0x004A0910 std::_Unguarded_partition<AddInItem*,AddInItemPriorityLess>
template std::_Compiler_pair<AddInItem*, AddInItem*> std::_Unguarded_partition(AddInItem*, AddInItem*, AddInItemPriorityLess);
