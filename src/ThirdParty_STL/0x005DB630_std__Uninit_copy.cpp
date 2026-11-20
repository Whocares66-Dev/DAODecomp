#include <memory>
struct AddInRecord {
    char data[0x2a4];
    AddInRecord(const AddInRecord&);
    ~AddInRecord();
};
// FUNCTION: 0x005DB630 std::_Uninit_copy<AddInRecord*,AddInRecord*>
template AddInRecord* std::_Uninit_copy(AddInRecord*, AddInRecord*, AddInRecord*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
