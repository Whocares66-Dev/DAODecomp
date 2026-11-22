#include "AddInItem.h"  // verified class header (tools/adopt.py)
// AddInItem.h supplies std::pair; do not redeclare it through <utility>.
#include <iosfwd>
#define _UTILITY_
namespace std { template<class T> void swap(T&, T&); }
#include <algorithm>
class AddInItemPriorityLess {
public:
    bool operator()(AddInItem, AddInItem) const;
};
// FUNCTION: 0x0049E080 std::_Pop_heap
template void std::_Pop_heap(AddInItem*, AddInItem*, AddInItem*, AddInItem, AddInItemPriorityLess, int*);

