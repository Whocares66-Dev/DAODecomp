#include <hash_map>
#include <wchar.h>
unsigned int __cdecl Crc32Wide(void*, int);
struct Compare {
 enum { bucket_size = 4, min_buckets = 8 };
 size_t operator()(const wchar_t* s) const { return Crc32Wide((void*)s, (int)wcslen(s)); }
 bool operator()(const wchar_t* a, const wchar_t* b) const { return wcscmp(a,b)<0; }
};
// Inserts a wide-string keyed value into a hash table.
// FUNCTION: 0x00812940 stdext::_Hash::insert
typedef stdext::_Hash<stdext::_Hmap_traits<const wchar_t*, int, Compare, std::allocator<std::pair<const wchar_t* const, int> >, false> > Hash;
template Hash::_Pairib Hash::insert(const Hash::value_type&);

