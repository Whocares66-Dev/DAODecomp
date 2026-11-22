#define wstring stl_wstring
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
#undef wstring
#include "InputMapper/Entry.h"  // verified class header (tools/adopt.py)

namespace std {
template<> inline InputMapper::Entry* _Copy_backward_opt<InputMapper::Entry*, InputMapper::Entry*, forward_iterator_tag>(
    InputMapper::Entry* first, InputMapper::Entry* last, InputMapper::Entry* dest,
    forward_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag) {
    while (first != last) {
        --dest;
        --last;
        int* d = reinterpret_cast<int*>(dest);
        const int* o = reinterpret_cast<const int*>(last);
        d[0] = o[0];
        d[1] = o[1];
        d[2] = o[2];
        d[3] = o[3];
        d[4] = o[4];
        d[5] = o[5];
        d[6] = o[6];
        d[7] = o[7];
        d[8] = o[8];
        d[9] = o[9];
    }
    return dest;
}
}
// FUNCTION: 0x005DF700 std::_Copy_backward_opt<InputMapper::Entry*>
void* g_0_0 = (void*)(InputMapper::Entry*(*)(InputMapper::Entry*,InputMapper::Entry*,InputMapper::Entry*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<InputMapper::Entry*,InputMapper::Entry* >;
void* g_0_1 = (void*)(InputMapper::Entry*(*)(InputMapper::Entry*,InputMapper::Entry*,InputMapper::Entry*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<InputMapper::Entry*,InputMapper::Entry*,std::random_access_iterator_tag >;
void* g_0_2 = (void*)(InputMapper::Entry*(*)(InputMapper::Entry*,InputMapper::Entry*,InputMapper::Entry*,std::random_access_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<InputMapper::Entry*,InputMapper::Entry*,std::random_access_iterator_tag >;
void* g_0_3 = (void*)(InputMapper::Entry*(*)(InputMapper::Entry*,InputMapper::Entry*,InputMapper::Entry*,std::forward_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<InputMapper::Entry*,InputMapper::Entry*,std::forward_iterator_tag >;
void* g_0_4 = (void*)(InputMapper::Entry*(*)(InputMapper::Entry*,InputMapper::Entry*,InputMapper::Entry*,std::forward_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<InputMapper::Entry*,InputMapper::Entry*,std::forward_iterator_tag >;
