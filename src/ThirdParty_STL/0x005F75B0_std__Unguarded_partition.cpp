#include <algorithm>
#include <functional>
#include "AddInRecord.h"  // verified class header (tools/adopt.py)
namespace std { template<> struct less<AddInRecord> { __forceinline bool operator()(const AddInRecord& a, const AddInRecord& b) const { return a < b; } }; }
// FUNCTION: 0x005F75B0 std::_Unguarded_partition<AddInRecord*>
template std::pair<AddInRecord*, AddInRecord*> std::_Unguarded_partition(AddInRecord*, AddInRecord*, std::less<AddInRecord>);

