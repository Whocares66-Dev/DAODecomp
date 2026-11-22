#include "AddInItem.h"
#include <iosfwd>
// AddInItem.h supplies std::pair; avoid redeclaring it in utility.
#define _UTILITY_
namespace std { template<class T> void swap(T&, T&); }
#include <xutility>

namespace std {
template<class In, class Out> Out _Copy_backward(In first, In last, Out dest) {
    int local4 = 0;
    int local8 = 0;
    _Copy_backward_opt(first, last, dest, random_access_iterator_tag(), _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return dest - (last - first);
}
}
// FUNCTION: 0x0049D5D0 std::_Copy_backward<AddInItem*,AddInItem*>
template AddInItem* std::_Copy_backward(AddInItem*, AddInItem*, AddInItem*);
