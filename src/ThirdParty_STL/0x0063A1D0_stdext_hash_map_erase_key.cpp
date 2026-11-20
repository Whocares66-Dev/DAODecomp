#include <hash_map>
#include <string>
typedef stdext::_Hmap_traits<std::wstring, void*, stdext::hash_compare<std::wstring, std::less<std::wstring> >, std::allocator<std::pair<const std::wstring, void*> >, false> Traits;
// FUNCTION: 0x0063A1D0 stdext::_Hash<stdext::_Hmap_traits<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> >,void *,stdext::hash_compare<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> >,std::less<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > > >,std::allocator<std::pair<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > const ,void *> >,0> >::erase
template class stdext::_Hash<Traits>;
