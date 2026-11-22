#include <string>
#include <algorithm>
// Keep the header's legacy string declaration separate from the STL type.
#define std EntryHeaderStd
#include "InputMapper/Entry.h"
#undef std
template<> std::wstring& std::wstring::operator=(const std::wstring&);
// FUNCTION: 0x0087B7F0 std::_Copy_backward_opt
template<> InputMapper::Entry* std::_Copy_backward_opt(InputMapper::Entry* first, InputMapper::Entry* last, InputMapper::Entry* dest, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag)
{
    while (first != last) {
        --dest;
        --last;
        dest->word = last->word;
        dest->state = last->state;
        reinterpret_cast<std::wstring&>(dest->text) = reinterpret_cast<const std::wstring&>(last->text);
        dest->ignoreModifiers = last->ignoreModifiers;
    }
    return dest;
}
