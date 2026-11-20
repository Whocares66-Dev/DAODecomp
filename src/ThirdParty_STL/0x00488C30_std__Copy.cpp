#include <algorithm>
#include <string>
namespace Online {
struct DatedRecord {
    int data[37];
    DatedRecord& operator=(const DatedRecord& other) {
        for (int i = 0; i < 37; ++i) data[i] = other.data[i];
        return *this;
    }
    bool operator==(const DatedRecord& other) const { return data[0] == other.data[0]; }
    bool operator<(const DatedRecord& other) const { return data[0] < other.data[0]; }
};
}
namespace std {
template<class In, class Out> Out _Copy(In first, In last, Out dest) {
    _Copy_opt(first, last, dest, random_access_iterator_tag(), _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return dest + (last - first);
}
}
// FUNCTION: 0x00488C30 std::_Copy<Online::DatedRecord*,Online::DatedRecord*>
template Online::DatedRecord* std::_Copy(Online::DatedRecord*, Online::DatedRecord*, Online::DatedRecord*);
