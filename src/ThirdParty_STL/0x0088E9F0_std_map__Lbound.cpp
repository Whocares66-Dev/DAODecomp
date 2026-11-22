#include <string>
#include <map>

// Use the compiler string and distinguish the verified header's compact trees.
#define STDWSTRING_H
#define _Tree InputModeGroupTree
#define map InputModeGroupMap
#include "InputModeGroup.h"
#undef map
#undef _Tree
#undef STDWSTRING_H

// FUNCTION: 0x0088E9F0 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,InputModeGroup>>::_Lbound
typedef std::_Tree<std::_Tmap_traits<std::wstring, InputModeGroup, std::less<std::wstring>,
    std::allocator<std::pair<const std::wstring, InputModeGroup> >, false> > InputModeGroupValueTree;
template InputModeGroupValueTree::_Nodeptr InputModeGroupValueTree::_Lbound(const std::wstring&) const;
