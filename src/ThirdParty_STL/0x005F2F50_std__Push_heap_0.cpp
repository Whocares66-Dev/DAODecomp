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
// FUNCTION: 0x005F2F50 std::_Push_heap<AddInRecord*>
template void std::_Push_heap(AddInRecord*, int, int, AddInRecord);
