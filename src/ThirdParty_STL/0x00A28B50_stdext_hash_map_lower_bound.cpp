#include <hash_map>
#include <string>
unsigned int __cdecl Crc32Wide(void*, int);
struct HashCompare {
    enum { bucket_size = 4, min_buckets = 8 };
    size_t operator()(const std::wstring& s) const { return Crc32Wide((void*)s.c_str(), s.size()); }
    bool operator()(const std::wstring& a, const std::wstring& b) const { return a < b; }
};
typedef stdext::_Hmap_traits<std::wstring, int, HashCompare, std::allocator<std::pair<const std::wstring, int> >, false> Traits;
typedef stdext::_Hash<Traits> Hash;
// FUNCTION: 0x00A28B50 stdext::_Hash::lower_bound
template Hash::iterator Hash::lower_bound(const std::wstring&);
