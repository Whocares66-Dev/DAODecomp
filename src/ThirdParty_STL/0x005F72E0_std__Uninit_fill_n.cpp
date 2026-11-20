#include <memory>
#include <algorithm>

class AddInRecord {
public:
    int data[169];
    AddInRecord(const AddInRecord&);
    ~AddInRecord();
};

// FUNCTION: 0x005F72E0 std::_Uninit_fill_n<AddInRecord*,unsigned int,AddInRecord>
template void std::_Uninit_fill_n<AddInRecord*, unsigned int, AddInRecord, std::allocator<AddInRecord> >(AddInRecord*, unsigned int, const AddInRecord&, std::allocator<AddInRecord>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
