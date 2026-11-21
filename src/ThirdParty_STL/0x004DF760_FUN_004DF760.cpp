#include <hash_map>
struct HashIdentity {
    enum { bucket_size = 4, min_buckets = 8 };
    size_t operator()(unsigned int key) const { return key; }
    bool operator()(unsigned int a, unsigned int b) const { return a < b; }
};
typedef stdext::_Hmap_traits<unsigned int, unsigned int, HashIdentity, std::allocator<std::pair<const unsigned int, unsigned int> >, false> Traits;
// Erases an iterator from the hash table and its bucket index.
// FUNCTION: 0x004DF760 stdext::_Hash::erase
template class stdext::_Hash<Traits>;
