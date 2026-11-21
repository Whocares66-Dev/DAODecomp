#include <algorithm>
class AddInRecord {
public:
    char data[0x2a4];
    AddInRecord(const AddInRecord&);
    AddInRecord& operator=(const AddInRecord&);
    ~AddInRecord();
};
// FUNCTION: 0x005F30A0 std::_Rotate<AddInRecord*>
void (*force_it)(AddInRecord*, AddInRecord*, AddInRecord*, int*, AddInRecord*) = &std::_Rotate<AddInRecord*, int, AddInRecord>;
