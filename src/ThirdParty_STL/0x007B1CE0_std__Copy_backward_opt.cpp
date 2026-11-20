#include <algorithm>
#include <string>

template<> std::wstring& std::wstring::operator=(const std::wstring&);

struct Rec40 {
    std::wstring first;
    std::wstring second;
    unsigned int value;
    float weight;
    Rec40& operator=(const Rec40& other) {
        first = other.first;
        second = other.second;
        value = other.value;
        weight = other.weight;
        return *this;
    }
};

// FUNCTION: 0x007B1CE0 std::_Copy_backward_opt<Rec40>
template Rec40* std::_Copy_backward_opt(
    Rec40*, Rec40*, Rec40*, std::random_access_iterator_tag,
    std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

