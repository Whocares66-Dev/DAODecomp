#include <algorithm>
#include <functional>
struct AddInRecord { char data[0x2a4]; bool operator<(const AddInRecord&) const; };
// FUNCTION: 0x005F7440 std::_Median<AddInRecord*>
template void std::_Median(AddInRecord*, AddInRecord*, AddInRecord*, std::less<AddInRecord>);
