#define _SECURE_SCL 1
#include "D3DDriver/D3DUmbraRenderer.h"
#include <algorithm>

typedef D3DDriver::DebugLine DL;

namespace std {
template<> inline DL* _Copy_backward_opt<DL*, DL*, forward_iterator_tag>(
    DL* first, DL* last, DL* dest, forward_iterator_tag,
    _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag)
{
    while (first != last) {
        --dest;
        --last;
        dest->from = last->from;
        dest->to = last->to;
        dest->c0 = last->c0;
        dest->c1 = last->c1;
        dest->c2 = last->c2;
        dest->c3 = last->c3;
    }
    return dest;
}
}

// FUNCTION: 0x008229E0 std::_Copy_backward_opt<D3DDriver::DebugLine*,D3DDriver::DebugLine*>
template DL* std::_Copy_backward_opt<DL*, DL*>(DL*, DL*, DL*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
