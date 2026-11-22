#include <string>
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string(); }
#include <map>

// Keep the header's reconstructed containers separate from the VC8 STL.
#define std InputModeGroupHeaderStd
#include "InputModeGroup.h"
#undef std

// FUNCTION: 0x00890890 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,InputModeGroup>>::_Erase
template class std::map<std::wstring, InputModeGroup>; template class std::_Tree<std::_Tmap_traits<std::wstring, InputModeGroup, std::less<std::wstring>, std::allocator<std::pair<const std::wstring, InputModeGroup> >, false> >;
