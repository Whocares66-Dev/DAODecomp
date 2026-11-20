#include <memory>
struct AddInItem {
    char data[0x1d0];
    AddInItem(const AddInItem&);
    ~AddInItem();
};
// FUNCTION: 0x0049FE20 std::_Uninit_copy<AddInItem*>
template AddInItem* std::_Uninit_copy(AddInItem*, AddInItem*, AddInItem*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
