#include <string>
#include <hash_map>
unsigned int Crc32Wide(void*, int);
struct ECHashParams : stdext::hash_compare<std::wstring> {
    size_t operator()(const std::wstring& s) const { return Crc32Wide((void*)s.c_str(), s.size()); }
    bool operator()(const std::wstring& a, const std::wstring& b) const { return a < b; }
};
typedef stdext::hash_map<std::wstring,void*,ECHashParams> Map;
// FUNCTION: 0x00518E40 stdext::_Hash::equal_range
template class stdext::_Hash<stdext::_Hmap_traits<std::wstring,void*,ECHashParams,std::allocator<std::pair<const std::wstring,void*> >,false> >;
