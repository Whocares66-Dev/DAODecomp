#pragma inline_depth(0)
#include <string>
#include <algorithm>
struct AreaEntry {
    float f0;
    float f1, f2, f3, f4, f5;
    std::wstring a;
    std::wstring b;
};
namespace std {
// FUNCTION: 0x0067BD10 std::fill<AreaEntry*,AreaEntry>
template<> void fill<AreaEntry*, AreaEntry>(AreaEntry* first, AreaEntry* last, const AreaEntry& val)
{
    if (first == last) return;
    const std::wstring* pa = &val.a;
    float* p = &first->f5;
    do {
        first->f0 = val.f0;
        p[-4] = val.f1; p[-3] = val.f2; p[-2] = val.f3; p[-1] = val.f4; p[0] = val.f5;
        std::wstring* s = (std::wstring*)(p + 1);
        *s = *pa;
        s[1] = val.b;
        ++first;
        p += 20;
    } while (first != last);
}
}
