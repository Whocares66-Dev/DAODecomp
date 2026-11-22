#include <map>
#include <string>
namespace std { template<> basic_string<wchar_t>::~basic_string(); }
// FUNCTION: 0x005B7C50 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,unsigned int>>::erase
template class std::_Tree<std::_Tmap_traits<std::wstring,unsigned int,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,unsigned int> >,false> >;
