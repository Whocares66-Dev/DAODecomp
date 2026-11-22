#include <hash_map>
#include <string>
struct HashUnsigned {
 enum { bucket_size = 4, min_buckets = 8 };
 size_t operator()(unsigned int x) const { return x; }
 bool operator()(unsigned int x, unsigned int y) const { return x < y; }
};
typedef stdext::_Hmap_traits<unsigned int, std::wstring, HashUnsigned, std::allocator<std::pair<const unsigned int, std::wstring> >, false> Traits;
// Inserts a key and value into the hash table, splitting a bucket if needed.
// FUNCTION: 0x00636350 stdext::_Hash::insert
template class stdext::_Hash<Traits>;
