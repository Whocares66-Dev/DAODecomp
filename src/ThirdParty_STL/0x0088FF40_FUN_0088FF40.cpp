#include <map>
#include <string>
struct InputModeGroup { std::wstring w; int d[27]; bool operator==(const InputModeGroup& o) const { return d[0] == o.d[0]; } bool operator<(const InputModeGroup& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x0088FF40 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,InputModeGroup>>::_Insert
template class std::map<std::wstring,InputModeGroup>; template class std::_Tree<std::_Tmap_traits<std::wstring,InputModeGroup,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,InputModeGroup> >,false> >;
