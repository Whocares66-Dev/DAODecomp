#include <algorithm>
class AddInItem {
public:
    char pad[0x1d0];
    AddInItem(const AddInItem&);
    AddInItem& operator=(const AddInItem&);
    ~AddInItem();
};
class AddInItemPriorityLess {
public:
    bool operator()(AddInItem, AddInItem) const;
};
namespace std { template<> void iter_swap<AddInItem*, AddInItem*>(AddInItem*, AddInItem*); }
// FUNCTION: 0x0049DD70 std::_Med3<AddInItem*,AddInItemPriorityLess>
template void std::_Med3(AddInItem*, AddInItem*, AddInItem*, AddInItemPriorityLess);
