#include <algorithm>
namespace Online {
struct DatedRecord {
    int data[37];
    DatedRecord& operator=(const DatedRecord& other) {
        for (int i = 0; i < 37; ++i) data[i] = other.data[i];
        return *this;
    }
};
}
namespace std {
template<class In, class Out> Out _Copy_backward(In first, In last, Out dest) {
    _Copy_backward_opt(first, last, dest, random_access_iterator_tag(), _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return dest - (last - first);
}
}
// FUNCTION: 0x00488C90 std::_Copy_backward<Online::DatedRecord*,Online::DatedRecord*>
template Online::DatedRecord* std::_Copy_backward(Online::DatedRecord*, Online::DatedRecord*, Online::DatedRecord*);
