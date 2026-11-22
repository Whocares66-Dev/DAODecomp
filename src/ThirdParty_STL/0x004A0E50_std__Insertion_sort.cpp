#include "AddInItem.h"
// Keep the compiler utility pair separate from the verified header's pair.
#define pair _Compiler_pair
#include <algorithm>
#undef pair
struct AddInItemPriorityLess {
    bool operator()(AddInItem a, AddInItem b) const { return a.unk13C < b.unk13C; }
};
// FUNCTION: 0x004A0E50 std::_Insertion_sort<AddInItem*,AddInItemPriorityLess>
void (*force_it)(AddInItem*, AddInItem*, AddInItemPriorityLess) = &std::_Insertion_sort<AddInItem*, AddInItemPriorityLess>;
