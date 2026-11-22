#include <algorithm>
#include "AddInRecord.h"  // verified class header (tools/adopt.py)
struct AddInRecordLess { __forceinline bool operator()(AddInRecord a, AddInRecord b) const { return a.sortKey < b.sortKey; } };
// FUNCTION: 0x005F43B0 std::_Adjust_heap<AddInRecord*>
template void std::_Adjust_heap(AddInRecord*, int, int, AddInRecord, AddInRecordLess);
