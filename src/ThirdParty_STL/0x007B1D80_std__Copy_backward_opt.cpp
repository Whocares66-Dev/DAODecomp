#include <algorithm>
namespace std { struct wstring { int pad[7]; wstring& operator=(const wstring&); }; }
struct Rec54 {
    std::wstring a;
    std::wstring b;
    std::wstring c;
    __forceinline Rec54& operator=(const Rec54& o) {
        a = o.a;
        b = o.b;
        c = o.c;
        return *this;
    }
};
// FUNCTION: 0x007B1D80 std::_Copy_backward_opt<Rec54>
template Rec54* std::_Copy_backward_opt(Rec54*, Rec54*, Rec54*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
