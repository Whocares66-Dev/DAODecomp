#pragma inline_depth(0)
// Reserve std::wstring for the storage declaration in the verified header.
#define wstring msvc_wstring
#include <string>
#include <algorithm>
#undef wstring
#include "AreaEntry.h"

namespace std {
// FUNCTION: 0x0067BD10 std::fill<AreaEntry*,AreaEntry>
template<> void fill<AreaEntry*, AreaEntry>(AreaEntry* first, AreaEntry* last, const AreaEntry& val)
{
    if (first == last) return;
    const std::basic_string<wchar_t>* pa = (const std::basic_string<wchar_t>*)&val.name;
    float* p = &first->named.f2;
    do {
        first->box.f0 = val.box.f0;
        p[-4] = val.box.f1; p[-3] = val.box.f2; p[-2] = val.named.f0; p[-1] = val.named.f1; p[0] = val.named.f2;
        std::basic_string<wchar_t>* s = (std::basic_string<wchar_t>*)(p + 1);
        *s = *pa;
        s[1] = *(const std::basic_string<wchar_t>*)&val.path;
        ++first;
        p += 20;
    } while (first != last);
}
}
