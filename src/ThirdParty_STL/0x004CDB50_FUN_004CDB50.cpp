#include <hash_map>
#include <string>
unsigned int __cdecl Crc32Wide(void*, int);
struct Compare {
 enum { bucket_size = 4, min_buckets = 8 };
 size_t operator()(const std::wstring* s) const { return Crc32Wide((void*)s->c_str(), s->size()); }
 bool operator()(const std::wstring* a, const std::wstring* b) const { return *a < *b; }
};
// Inserts a string-keyed value into a hash table.
// FUNCTION: 0x004CDB50 stdext::_Hash::insert
template class stdext::_Hash<stdext::_Hmap_traits<std::wstring*, int, Compare, std::allocator<std::pair<std::wstring* const, int> >, false> >;
