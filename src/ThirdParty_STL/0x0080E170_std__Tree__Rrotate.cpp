#include <map>
#include <string>
struct RefHandle { int value[2]; };
// FUNCTION: 0x0080E170 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,RefHandle>>::_Rrotate
template class std::_Tree<std::_Tmap_traits<std::wstring,RefHandle,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,RefHandle> >,false> >;
