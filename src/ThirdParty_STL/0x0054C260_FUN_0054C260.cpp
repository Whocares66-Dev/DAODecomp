#include <string>
#include <hash_map>
unsigned int __cdecl Crc32Wide(void*, int);
struct WideCompare {
 enum { bucket_size = 4, min_buckets = 8 };
 size_t operator()(const std::wstring& s) const { return Crc32Wide((void*)s.c_str(), s.size()); }
 bool operator()(const std::wstring& a, const std::wstring& b) const { return a < b; }
};
typedef stdext::_Hmap_traits<std::wstring, int, WideCompare, std::allocator<std::pair<const std::wstring, int> >, false> Traits;
// Inserts a wide-string keyed value into the hash table, splitting a bucket if needed.
// FUNCTION: 0x0054C260 stdext::_Hash::insert
template class stdext::_Hash<Traits>;
