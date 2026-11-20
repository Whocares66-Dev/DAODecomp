#include <algorithm>
struct AddInRecord {
    char data[0x2a4];
    AddInRecord(const AddInRecord&);
    AddInRecord& operator=(const AddInRecord&);
    ~AddInRecord();
};
// FUNCTION: 0x005F2EA0 std::swap<AddInRecord>
template void std::swap<AddInRecord>(AddInRecord&, AddInRecord&);
