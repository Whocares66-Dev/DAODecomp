#include <algorithm>

// Stand-in for the 12-byte element: an int, a Resources at +4, a byte at +8.
class Resources {
public:
    Resources& operator=(const Resources& other);
    int unk0;
};

struct Elem12 {
    int a;
    Resources r;
    unsigned char b;
};

// FUNCTION: 0x004E42B0 std::_Copy_backward_opt
template Elem12* std::_Copy_backward_opt<Elem12*, Elem12*>(Elem12*, Elem12*, Elem12*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
