#include <algorithm>
#include "SmartData/TokenPath.h"  // verified class header (tools/adopt.py)
namespace SmartData {  }
namespace std {
template<class In, class Out> Out _Copy(In first, In last, Out dest) {
    _Copy_opt(first, last, dest, random_access_iterator_tag(), _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return dest + (last - first);
}
}
// FUNCTION: 0x005C7600 std::_Copy<SmartData::TokenPath*,SmartData::TokenPath*>
template SmartData::TokenPath* std::_Copy(SmartData::TokenPath*, SmartData::TokenPath*, SmartData::TokenPath*);
