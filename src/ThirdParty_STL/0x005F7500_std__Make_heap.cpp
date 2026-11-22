#include <algorithm>
#include "AddInRecord.h"  // verified class header (tools/adopt.py)

struct Pred { int unk0; bool operator()(const AddInRecord&, const AddInRecord&) const; };
// FUNCTION: 0x005F7500 std::_Make_heap<AddInRecord*>
template void std::_Make_heap<AddInRecord*, int, AddInRecord, Pred>(AddInRecord*, AddInRecord*, Pred, int*, AddInRecord*);
