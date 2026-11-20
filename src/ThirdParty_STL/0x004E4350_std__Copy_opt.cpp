#include <algorithm>
class Resources {
public:
    void* resource;
    Resources& operator=(const Resources& other);
};
struct Elem12 {
    int first;
    Resources resources;
    unsigned char flag;

};
// FUNCTION: 0x004E4350 std::_Copy_opt<Elem12*>
template Elem12* std::_Copy_opt(Elem12*, Elem12*, Elem12*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
