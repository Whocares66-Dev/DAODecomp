#include <hash_set>
struct HashCompare { enum { bucket_size = 4, min_buckets = 8 }; size_t operator()(int x) const { return x; } bool operator()(int a, int b) const { return a < b; } };
typedef stdext::_Hset_traits<int, HashCompare, std::allocator<int>, false> Traits;
// Inserts an integer into a hash set.
// FUNCTION: 0x00878950 stdext::_Hash::insert
template class stdext::_Hash<Traits>;
