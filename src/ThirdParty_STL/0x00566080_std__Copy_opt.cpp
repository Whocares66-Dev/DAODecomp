#include <algorithm>
#include "InputMapper/Entry.h"  // verified class header (tools/adopt.py)

namespace std {
template<> inline InputMapper::Entry* _Copy_opt<InputMapper::Entry*, InputMapper::Entry*, forward_iterator_tag>(
    InputMapper::Entry* first, InputMapper::Entry* last, InputMapper::Entry* dest,
    forward_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag)
{
    for (; first != last; ++dest, ++first) {
        int* d = reinterpret_cast<int*>(dest);
        const int* s = reinterpret_cast<const int*>(first);
        d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3]; d[4] = s[4];
        d[5] = s[5]; d[6] = s[6]; d[7] = s[7]; d[8] = s[8]; d[9] = s[9];
    }
    return dest;
}
}
// FUNCTION: 0x00566080 std::_Copy_opt<InputMapper::Entry*>
void* g_0_0 = (void*)(InputMapper::Entry*(*)(InputMapper::Entry*,InputMapper::Entry*,InputMapper::Entry*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_opt<InputMapper::Entry*,InputMapper::Entry* >;
void* g_0_1 = (void*)(InputMapper::Entry*(*)(InputMapper::Entry*,InputMapper::Entry*,InputMapper::Entry*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_opt<InputMapper::Entry*,InputMapper::Entry*,std::random_access_iterator_tag >;
void* g_0_2 = (void*)(InputMapper::Entry*(*)(InputMapper::Entry*,InputMapper::Entry*,InputMapper::Entry*,std::random_access_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_opt<InputMapper::Entry*,InputMapper::Entry*,std::random_access_iterator_tag >;
void* g_0_3 = (void*)(InputMapper::Entry*(*)(InputMapper::Entry*,InputMapper::Entry*,InputMapper::Entry*,std::forward_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_opt<InputMapper::Entry*,InputMapper::Entry*,std::forward_iterator_tag >;
void* g_0_4 = (void*)(InputMapper::Entry*(*)(InputMapper::Entry*,InputMapper::Entry*,InputMapper::Entry*,std::forward_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_opt<InputMapper::Entry*,InputMapper::Entry*,std::forward_iterator_tag >;


