#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

struct AddInItem { int d[116]; AddInItem& operator=(const AddInItem& o) { for (int i = 0; i < 116; ++i) d[i] = o.d[i]; return *this; } };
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
