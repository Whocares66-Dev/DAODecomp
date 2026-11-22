#include "AreaEntry.h"
#include <algorithm>
// Avoid colliding with the storage-only string declaration in the verified header.
#define wstring msvc_wstring
#include <string>
#undef wstring

template<> std::msvc_wstring& std::msvc_wstring::operator=(const std::msvc_wstring&);

inline AreaBox& AssignBox(AreaBox& dest, const AreaBox& src)
{
    dest.f0=src.f0; dest.f1=src.f1; dest.f2=src.f2; return dest;
}
inline AreaNamed& AssignNamed(AreaNamed& dest, const AreaNamed& src)
{
    dest.f0=src.f0; dest.f1=src.f1; dest.f2=src.f2; return dest;
}
inline AreaEntry& AssignEntry(AreaEntry& dest, const AreaEntry& src)
{
    AssignBox(dest.box, src.box);
    AssignNamed(dest.named, src.named);
    reinterpret_cast<std::msvc_wstring&>(dest.name) = reinterpret_cast<const std::msvc_wstring&>(src.name);
    reinterpret_cast<std::msvc_wstring&>(dest.path) = reinterpret_cast<const std::msvc_wstring&>(src.path);
    return dest;
}
// FUNCTION: 0x0067A9E0 std::_Copy_backward_opt<AreaEntry*,AreaEntry*>
template<> AreaEntry* std::_Copy_backward_opt(AreaEntry* first, AreaEntry* last, AreaEntry* dest, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag)
{
    while (first != last)
        AssignEntry(*--dest, *--last);
    return dest;
}
