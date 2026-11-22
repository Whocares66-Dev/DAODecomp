#include <algorithm>
#include "AddInRecord.h"  // verified class header (tools/adopt.py)

struct Predicate { int value; bool operator()(const AddInRecord&, const AddInRecord&) const; };
// FUNCTION: 0x005F7ED0 std::_Sort_heap
template void std::_Sort_heap(AddInRecord*, AddInRecord*, Predicate);
