#include <algorithm>
#include <string>
#pragma inline_depth(0)

struct Elem36 {
    int first;
    char second;
    char third;
    std::wstring text;
    __forceinline Elem36& operator=(const Elem36& other) {
        first = other.first;
        second = other.second;
        third = other.third;
        text = other.text;
        return *this;
    }
};

// FUNCTION: 0x00560320 std::_Copy_backward_opt<Elem36*,Elem36*>
template Elem36* __cdecl std::_Copy_backward_opt(Elem36*, Elem36*, Elem36*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
