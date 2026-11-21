#include <algorithm>
#include "Online/DatedRecord.h"  // verified class header (tools/adopt.py)
namespace Online {

}
namespace std {
template<class In, class Out> Out _Copy_backward(In first, In last, Out dest) {
    _Copy_backward_opt(first, last, dest, random_access_iterator_tag(), _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return dest - (last - first);
}
}
// FUNCTION: 0x00488C90 std::_Copy_backward<Online::DatedRecord*,Online::DatedRecord*>
template Online::DatedRecord* std::_Copy_backward(Online::DatedRecord*, Online::DatedRecord*, Online::DatedRecord*);
