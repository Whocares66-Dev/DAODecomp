#include <string>
#include <hash_map>
unsigned int Crc32Wide(void*, int);
struct Resources { int d[1]; };
struct ECHashParams : stdext::hash_compare<std::wstring> {
 size_t operator()(const std::wstring& s) const { return Crc32Wide((void*)s.c_str(), s.size()); }
 bool operator()(const std::wstring& a, const std::wstring& b) const { return a < b; }
};
typedef stdext::_Hmap_traits<std::wstring, Resources, ECHashParams, std::allocator<std::pair<const std::wstring,Resources> >, false> Traits;
// Inserts a wide-string keyed resource into the hash table.
// FUNCTION: 0x006B36D0 stdext::_Hash::insert
template class stdext::_Hash<Traits>;
