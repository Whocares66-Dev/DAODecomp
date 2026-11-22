#include <map>
#include <string>

// Keep the header's reconstructed containers separate from the VC8 STL.
#define std InputModeGroupHeaderStd
#include "InputModeGroup.h"
#undef std

// FUNCTION: 0x0088E6A0 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,InputModeGroup>>::_Max
template class std::_Tree<std::_Tmap_traits<std::wstring,InputModeGroup,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,InputModeGroup> >,false> >;
