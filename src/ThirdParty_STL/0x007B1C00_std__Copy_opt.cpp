#include <algorithm>
// Supply the assignment declaration missing from the legacy string header.
// The typedef consumes the original padding extent without adding storage.
#define pad pad[0x1c]; wstring& operator=(const wstring&); typedef char PaddingExtent
#include "Rec4C.h"  // verified class header (tools/adopt.py)
#undef pad

// FUNCTION: 0x007B1C00 std::_Copy_opt<Rec4C>
template<> Rec4C* std::_Copy_opt<Rec4C*, Rec4C*, std::random_access_iterator_tag>(Rec4C* first, Rec4C* last, Rec4C* dest, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag) {
    for (; first != last; ++dest, ++first) {
        dest->name = first->name;
        dest->other = first->other;
        dest->unk38 = first->unk38;
        dest->vec.VectorUA4f::VectorUA4f(first->vec);
    }
    return dest;
}
