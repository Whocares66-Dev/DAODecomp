#include <functional>

struct Key {
    unsigned lo, hi;

    __forceinline bool operator<(const Key& rhs) const {
        return hi < rhs.hi || (hi == rhs.hi && lo < rhs.lo);
    }
};

// FUNCTION: 0x0067A640 std::less<Key>::operator()
template class std::less<Key>;
