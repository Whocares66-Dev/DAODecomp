#include <algorithm>
#include "AreaEntry.h"

// AreaEntry.h declares the storage for a VC8 wide string. Use the library
// implementation for assignment, which must copy the owned characters.
#define wstring vc8_wstring
#include <string>
#undef wstring

namespace std {
template<>
inline AreaEntry* _Copy_opt(AreaEntry* first, AreaEntry* last, AreaEntry* dest,
    forward_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag)
{
    for (; first != last; ++dest, ++first) {
        dest->box = first->box;
        dest->named = first->named;
        reinterpret_cast<vc8_wstring&>(dest->name) = reinterpret_cast<const vc8_wstring&>(first->name);
        reinterpret_cast<vc8_wstring&>(dest->path) = reinterpret_cast<const vc8_wstring&>(first->path);
    }
    return dest;
}
}

// FUNCTION: 0x0067D410 std::_Copy_opt<AreaEntry*,AreaEntry*>
template AreaEntry* std::_Copy_opt(AreaEntry*, AreaEntry*, AreaEntry*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
