#include <algorithm>
#include "AddInRecord.h"  // verified class header (tools/adopt.py)

struct AddInRecordLess { int unk0; bool operator()(const AddInRecord&, const AddInRecord&) const; };
// FUNCTION: 0x005F89A0 std::_Sort<AddInRecord*,int>
template void std::_Sort(AddInRecord*, AddInRecord*, int, AddInRecordLess);
