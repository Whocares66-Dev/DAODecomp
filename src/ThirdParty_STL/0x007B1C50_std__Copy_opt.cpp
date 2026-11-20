#include <algorithm>
#include <string>
#pragma inline_depth(0)

struct Rec54 {
    std::wstring first;
    std::wstring second;
    std::wstring third;
    __forceinline Rec54& operator=(const Rec54& other) {
        first = other.first;
        second = other.second;
        third = other.third;
        return *this;
    }
};

// FUNCTION: 0x007B1C50 std::_Copy_opt<Rec54*>
template Rec54* std::_Copy_opt(Rec54*, Rec54*, Rec54*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
