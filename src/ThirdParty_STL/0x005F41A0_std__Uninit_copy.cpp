#include <memory>
struct AddInXmlEntry {
    char data[0x2c4];
    AddInXmlEntry(const AddInXmlEntry&);
    ~AddInXmlEntry();
};
// FUNCTION: 0x005F41A0 std::_Uninit_copy<AddInXmlEntry*>
void* force_it = (void*)(AddInXmlEntry*(*)(AddInXmlEntry*, AddInXmlEntry*, AddInXmlEntry*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_copy<AddInXmlEntry*, AddInXmlEntry*>;
