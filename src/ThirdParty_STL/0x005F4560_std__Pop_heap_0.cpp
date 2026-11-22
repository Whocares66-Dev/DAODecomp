#include <algorithm>
#include "AddInRecord.h"  // verified class header (tools/adopt.py)

struct Predicate { int value; bool operator()(const AddInRecord&, const AddInRecord&) const; };
// FUNCTION: 0x005F4560 std::_Pop_heap
template void std::_Pop_heap(AddInRecord*, AddInRecord*, AddInRecord*, AddInRecord, Predicate, int*);
