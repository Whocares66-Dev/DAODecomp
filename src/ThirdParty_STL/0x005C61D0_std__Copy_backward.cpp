#include <algorithm>
#include "SmartData/TokenPath.h"  // verified class header (tools/adopt.py)
namespace SmartData {  }
template<> SmartData::TokenPath* __cdecl std::_Copy_backward_opt<SmartData::TokenPath*, SmartData::TokenPath*, std::forward_iterator_tag>(SmartData::TokenPath*, SmartData::TokenPath*, SmartData::TokenPath*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
namespace std {
template<class T> T* _Copy_backward(T* first, T* last, T* destEnd) {
    int local4 = 0;
    int local8 = 0;
    _Copy_backward_opt(first, last, destEnd, forward_iterator_tag(), _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return destEnd - (last - first);
}
}
// FUNCTION: 0x005C61D0 std::_Copy_backward<SmartData::TokenPath*,SmartData::TokenPath*>
template SmartData::TokenPath* std::_Copy_backward(SmartData::TokenPath*, SmartData::TokenPath*, SmartData::TokenPath*);
