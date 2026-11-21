#include <hash_map>
#include <string>
class String { public: unsigned int LowerCaseCrc32(); };
struct Compare : stdext::hash_compare<std::wstring> {
    size_t operator()(const std::wstring& x) const { return ((String*)&x)->LowerCaseCrc32(); }
    bool operator()(const std::wstring& x, const std::wstring& y) const { return ((String*)&x)->LowerCaseCrc32() < ((String*)&y)->LowerCaseCrc32(); }
};
// FUNCTION: 0x005CD320 stdext::_Hash<stdext::_Hmap_traits<std::basic_string<wchar_t>,int>>::lower_bound
template class stdext::hash_map<std::wstring,int,Compare>;
