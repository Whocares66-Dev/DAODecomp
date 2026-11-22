#include <string>
#include <map>

// Use the SDK string and keep the verified header's layout templates distinct
// from the SDK tree whose member is instantiated below.
#define STDWSTRING_H
#define _Tree InputModeGroupTree
#define map InputModeGroupMap
#include "InputModeGroup.h"
#undef map
#undef _Tree

// FUNCTION: 0x004151A0 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,InputModeGroup>>::_Lbound
typedef std::_Tmap_traits<std::wstring, InputModeGroup*, std::less<std::wstring>,
    std::allocator<std::pair<const std::wstring, InputModeGroup*> >, false> InputModeGroupTraits;
template class std::_Tree<InputModeGroupTraits>;
