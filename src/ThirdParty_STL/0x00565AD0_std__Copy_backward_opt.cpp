#include <algorithm>
#include "InputMapper/Entry.h"  // verified class header (tools/adopt.py)

namespace std {
template<> InputMapper::Entry* _Copy_backward_opt<InputMapper::Entry*, InputMapper::Entry*, forward_iterator_tag>(
    InputMapper::Entry*, InputMapper::Entry*, InputMapper::Entry*,
    forward_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);
}
// FUNCTION: 0x00565AD0 std::_Copy_backward_opt<InputMapper::Entry*>
void* g_0_0 = (void*)(InputMapper::Entry*(*)(InputMapper::Entry*,InputMapper::Entry*,InputMapper::Entry*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<InputMapper::Entry*,InputMapper::Entry* >;
void* g_0_1 = (void*)(InputMapper::Entry*(*)(InputMapper::Entry*,InputMapper::Entry*,InputMapper::Entry*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<InputMapper::Entry*,InputMapper::Entry*,std::random_access_iterator_tag >;
void* g_0_2 = (void*)(InputMapper::Entry*(*)(InputMapper::Entry*,InputMapper::Entry*,InputMapper::Entry*,std::random_access_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<InputMapper::Entry*,InputMapper::Entry*,std::random_access_iterator_tag >;
void* g_0_3 = (void*)(InputMapper::Entry*(*)(InputMapper::Entry*,InputMapper::Entry*,InputMapper::Entry*,std::forward_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<InputMapper::Entry*,InputMapper::Entry*,std::forward_iterator_tag >;
void* g_0_4 = (void*)(InputMapper::Entry*(*)(InputMapper::Entry*,InputMapper::Entry*,InputMapper::Entry*,std::forward_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<InputMapper::Entry*,InputMapper::Entry*,std::forward_iterator_tag >;

