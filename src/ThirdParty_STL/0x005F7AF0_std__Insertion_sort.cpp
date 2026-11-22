#include <algorithm>
#include "AddInRecord.h"  // verified class header (tools/adopt.py)

struct AddInRecordLess { bool operator()(AddInRecord a, AddInRecord b) const { return a.sortKey < b.sortKey; } };
// FUNCTION: 0x005F7AF0 std::_Insertion_sort<AddInRecord*>
template void std::_Insertion_sort(AddInRecord*, AddInRecord*, AddInRecordLess);
