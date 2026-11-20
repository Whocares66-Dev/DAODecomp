#include <algorithm>
struct AddInRecord { int data[169]; AddInRecord(const AddInRecord&); AddInRecord& operator=(const AddInRecord&); ~AddInRecord(); };
struct Pred { int unk0; bool operator()(const AddInRecord&, const AddInRecord&) const; };
// FUNCTION: 0x005F7500 std::_Make_heap<AddInRecord*>
template void std::_Make_heap<AddInRecord*, int, AddInRecord, Pred>(AddInRecord*, AddInRecord*, Pred, int*, AddInRecord*);
