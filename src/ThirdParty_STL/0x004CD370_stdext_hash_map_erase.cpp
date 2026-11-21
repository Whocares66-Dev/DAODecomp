#include <hash_map>
#include <string>
unsigned int __cdecl Crc32Wide(void*, int);
struct Compare : stdext::hash_compare<std::wstring*> {
 size_t operator()(std::wstring* const& s) const { return Crc32Wide((void*)s->data(), (int)s->size()); }
 bool operator()(std::wstring* const& a, std::wstring* const& b) const { return a < b; }
};
typedef stdext::_Hmap_traits<std::wstring*, void*, Compare, std::allocator<std::pair<std::wstring* const, void*> >, false> Traits;
// FUNCTION: 0x004CD370 stdext::_Hash::erase
template class stdext::_Hash<Traits>;
