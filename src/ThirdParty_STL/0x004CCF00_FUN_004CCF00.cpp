#include <hash_set>
#include <string>
unsigned int __cdecl Crc32Wide(void*, int);
struct StringHash {
    enum { bucket_size = 4, min_buckets = 8 };
    size_t operator()(std::wstring* const& s) const { return Crc32Wide((void*)s->c_str(), s->size()); }
    bool operator()(std::wstring* const& a, std::wstring* const& b) const { return *a < *b; }
};
// Searches the hashed list for a wide string key.
// FUNCTION: 0x004CCF00 stdext::_Hash::lower_bound
template class stdext::_Hash<stdext::_Hset_traits<std::wstring*, StringHash, std::allocator<std::wstring*>, false> >;
