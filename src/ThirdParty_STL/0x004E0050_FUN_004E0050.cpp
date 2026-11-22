#include <hash_set>
struct IntHash {
 enum { bucket_size = 4, min_buckets = 8 };
 size_t operator()(int x) const { return x; }
 bool operator()(int a, int b) const { return a < b; }
};
typedef stdext::_Hset_traits<int, IntHash, std::allocator<int>, false> Traits;
typedef stdext::_Hash<Traits> Hash;
// FUNCTION: 0x004E0050 stdext::_Hash::insert
template Hash::_Pairib Hash::insert(const int&);
