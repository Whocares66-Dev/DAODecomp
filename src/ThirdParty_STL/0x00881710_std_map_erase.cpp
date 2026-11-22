#include <map>
#include <string>
template<> __declspec(noinline) std::basic_string<wchar_t>::~basic_string();
// FUNCTION: 0x00881710 std::_Tree<std::_Tmap_traits<unsigned int,std::basic_string<wchar_t>>>::erase
template class std::_Tree<std::_Tmap_traits<unsigned int,std::wstring,std::less<unsigned int>,std::allocator<std::pair<const unsigned int,std::wstring> >,false> >;
