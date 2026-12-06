#include "ECMemory/StringAllocator.h"
#include <string>

template <>
inline __declspec(noinline) std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::
    basic_string(
        const std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> > &_Right)
    : _Mybase(_Right._Alval)
{
    _Tidy();
    assign(_Right, 0, npos);
}

#include "ECBase/ECString.h"
#include "ECBase/ECList.h"
#include "ListWithDefault.h"

// FUNCTION: 0x00482350
template <> ECBase::ECList<IniSectionEntry>::ECList(IniSectionEntry fallback) : defaultValue(fallback.textref())
{
}

template <> ECBase::ECList<IniSectionEntry>::~ECList()
{
}
