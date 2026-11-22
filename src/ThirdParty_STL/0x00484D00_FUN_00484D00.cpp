#include <hash_map>
#include <string>
unsigned int Crc32Wide(void*, int);
struct WideHash {
 enum { bucket_size = 4, min_buckets = 8 };
 size_t operator()(const std::wstring& s) const { return Crc32Wide((void*)s.c_str(), s.size()); }
 bool operator()(const std::wstring& a, const std::wstring& b) const { return a < b; }
};
typedef stdext::_Hmap_traits<std::wstring, std::wstring, WideHash, std::allocator<std::pair<const std::wstring, std::wstring> >, false> Traits;
// Inserts a wide-string pair into a hash table, splitting a bucket when needed.
// FUNCTION: 0x00484D00 stdext::_Hash::insert
template class stdext::_Hash<Traits>;
