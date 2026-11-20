#include <vector>
#include <algorithm>
struct Elem8 { int value; };
struct Elem14 {
    unsigned short kind;
    unsigned short pad;
    std::vector<Elem8> values;
    Elem14& operator=(const Elem14& other) {
        kind = other.kind;
        values = other.values;
        return *this;
    }
};
// FUNCTION: 0x004E7E00 std::_Copy_opt<Elem14*>
template Elem14* std::_Copy_opt(Elem14*, Elem14*, Elem14*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
