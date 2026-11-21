#include <algorithm>
struct AddInRecord { int data[169]; AddInRecord(const AddInRecord&); AddInRecord& operator=(const AddInRecord&); ~AddInRecord(); };
struct AddInRecordLess { int unk0; bool operator()(const AddInRecord&, const AddInRecord&) const; };
// FUNCTION: 0x005F89A0 std::_Sort<AddInRecord*,int>
template void std::_Sort(AddInRecord*, AddInRecord*, int, AddInRecordLess);
