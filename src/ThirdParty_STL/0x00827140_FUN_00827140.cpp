#include <hash_map>
struct HashCompare
{
    enum
    {
        bucket_size = 4,
        min_buckets = 8
    };
    size_t operator()(unsigned x) const
    {
        return x;
    }
    bool operator()(unsigned a, unsigned b) const
    {
        return a < b;
    }
};
typedef stdext::_Hmap_traits<unsigned, unsigned, HashCompare, std::allocator<std::pair<const unsigned, unsigned> >,
                             false>
    Traits;
// Inserts a key-value pair into the hash table, splitting a bucket when
// needed.`n// FUNCTION: 0x00827140 stdext::_Hash::insert
template class stdext::_Hash<Traits>;
