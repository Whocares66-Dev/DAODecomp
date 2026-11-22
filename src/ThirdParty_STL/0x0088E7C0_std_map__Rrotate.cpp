#include <map>
#include <string>

// Keep the header's reconstructed containers separate from the VC8 STL.
#define std InputModeGroupHeaderStd
#include "InputModeGroup.h"
#undef std

typedef std::map<std::wstring, InputModeGroup>::_Mybase GroupTree;

// FUNCTION: 0x0088E7C0 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,InputModeGroup>>::_Rrotate
template void GroupTree::_Rrotate(GroupTree::_Nodeptr);
