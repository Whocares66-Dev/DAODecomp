#include <algorithm>
struct AddInRecord {
    char pad0[0x154];
    int sortKey;
    char pad158[0x14c];
    AddInRecord(const AddInRecord&);
    ~AddInRecord();
    AddInRecord& operator=(const AddInRecord&);
};
__forceinline bool operator<(AddInRecord a, AddInRecord b) { return a.sortKey < b.sortKey; }
struct AddInRecordLess { __forceinline bool operator()(AddInRecord a, AddInRecord b) const { return a.sortKey < b.sortKey; } };
// FUNCTION: 0x005F43B0 std::_Adjust_heap<AddInRecord*>
template void std::_Adjust_heap(AddInRecord*, int, int, AddInRecord, AddInRecordLess);

