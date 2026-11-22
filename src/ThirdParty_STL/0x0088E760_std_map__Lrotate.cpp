#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>
// Keep the header's reconstructed containers separate from the VC8 STL.
#define std InputModeGroupHeaderStd
#include "InputModeGroup.h"
#undef std

// FUNCTION: 0x0088E760 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,InputModeGroup>>::_Lrotate
template class std::map<std::wstring,InputModeGroup >; template class std::_Tree<std::_Tmap_traits<std::wstring,InputModeGroup,std::less<std::wstring >,std::allocator<std::pair<const std::wstring,InputModeGroup > >,false > >;
