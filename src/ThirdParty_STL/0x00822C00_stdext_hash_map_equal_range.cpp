#include <hash_map>
struct HashIdentity {
    enum { bucket_size = 4, min_buckets = 8 };
    size_t operator()(unsigned int key) const { return key; }
    bool operator()(unsigned int a, unsigned int b) const { return a < b; }
};
typedef stdext::_Hmap_traits<unsigned int, int, HashIdentity, std::allocator<std::pair<const unsigned int, int> >, false> Traits;
// FUNCTION: 0x00822C00 stdext::_Hash::equal_range
template class stdext::_Hash<Traits>;
