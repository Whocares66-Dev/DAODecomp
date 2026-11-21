#include <algorithm>
struct AddInRecord {
    int pad[0x154 / 4];
    int sortKey;
    int pad2[(0x2a4 - 0x158) / 4];
    AddInRecord(const AddInRecord&);
    ~AddInRecord();
    AddInRecord& operator=(const AddInRecord&);
};
struct AddInRecordLess { bool operator()(AddInRecord a, AddInRecord b) const { return a.sortKey < b.sortKey; } };
// FUNCTION: 0x005F7AF0 std::_Insertion_sort<AddInRecord*>
template void std::_Insertion_sort(AddInRecord*, AddInRecord*, AddInRecordLess);
