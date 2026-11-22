#include <algorithm>
#include "AreaEntry.h"

// Use VC8's string assignment for the string storage declared in AreaEntry.h.
#define wstring vc8_wstring
#include <string>
#undef wstring

namespace std {
template<> vc8_wstring& vc8_wstring::operator=(const vc8_wstring&);

// FUNCTION: 0x0067BCA0 std::_Copy_opt<AreaEntry*,AreaEntry*>
template<>
AreaEntry* _Copy_opt(AreaEntry* first, AreaEntry* last, AreaEntry* dest,
    random_access_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag)
{
    if (first != last) {
        float* out = &dest->named.f2;
        const float* in = &first->named.f2;
        do {
            dest->box.f0 = first->box.f0;
            out[-4] = in[-4];
            out[-3] = in[-3];
            out[-2] = in[-2];
            out[-1] = in[-1];
            *out = *in;
            vc8_wstring* destName = reinterpret_cast<vc8_wstring*>(out + 1);
            const vc8_wstring* srcName = reinterpret_cast<const vc8_wstring*>(in + 1);
            destName[0] = srcName[0];
            destName[1] = srcName[1];
            ++first;
            ++dest;
            out += sizeof(AreaEntry) / sizeof(float);
            in += sizeof(AreaEntry) / sizeof(float);
        } while (first != last);
    }
    return dest;
}
}
