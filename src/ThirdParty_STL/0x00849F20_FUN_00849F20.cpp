#include <hash_map>
#include <string>
unsigned int __cdecl Crc32Wide(void*, int);
struct Compare {
 enum { bucket_size = 4, min_buckets = 8 };
 size_t operator()(const std::wstring& s) const { return Crc32Wide((void*)s.c_str(), (int)s.size()); }
 bool operator()(const std::wstring& a, const std::wstring& b) const { return a < b; }
};
typedef stdext::_Hmap_traits<std::wstring, unsigned int, Compare, std::allocator<std::pair<const std::wstring, unsigned int> >, false> Traits;
// Inserts a wide-string keyed value into a hash table.
// FUNCTION: 0x00849F20 stdext::_Hash::insert
template class stdext::_Hash<Traits>;
