#include <algorithm>
#include "InputMapper/Entry.h"

namespace std {
template<> __declspec(noinline) InputMapper::Entry* _Copy_backward_opt<InputMapper::Entry*, InputMapper::Entry*, forward_iterator_tag>(InputMapper::Entry* first, InputMapper::Entry* last, InputMapper::Entry* dest, forward_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag) {
    while (first != last)
        *--dest = *--last;
    return dest;
}
}
// FUNCTION: 0x0087B910 std::_Copy_backward_opt<InputMapper::Entry*>
void* g_0_0 = (void*)(InputMapper::Entry*(*)(InputMapper::Entry*,InputMapper::Entry*,InputMapper::Entry*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<InputMapper::Entry*,InputMapper::Entry* >;
