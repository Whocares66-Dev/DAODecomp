#include <algorithm>
class AddInItem {
public:
    char pad[0x13c];
    int priority;
    char rest[0x90];
    AddInItem(const AddInItem&);
    AddInItem& operator=(const AddInItem&);
    ~AddInItem();
};
struct AddInItemPriorityLess {
    bool operator()(AddInItem a, AddInItem b) const { return a.priority < b.priority; }
};
namespace std { template<> void iter_swap<AddInItem*, AddInItem*>(AddInItem*, AddInItem*); }
// FUNCTION: 0x004A0910 std::_Unguarded_partition<AddInItem*,AddInItemPriorityLess>
template std::pair<AddInItem*, AddInItem*> std::_Unguarded_partition(AddInItem*, AddInItem*, AddInItemPriorityLess);
