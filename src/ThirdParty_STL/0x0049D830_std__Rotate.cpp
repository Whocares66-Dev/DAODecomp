#include <algorithm>
struct AddInItem {
    char data[0x1d0];
    AddInItem(const AddInItem&);
    ~AddInItem();
    AddInItem& operator=(const AddInItem&);
};
// FUNCTION: 0x0049D830 std::_Rotate<AddInItem*,int,AddInItem>
template void std::_Rotate(AddInItem*, AddInItem*, AddInItem*, int*, AddInItem*);
