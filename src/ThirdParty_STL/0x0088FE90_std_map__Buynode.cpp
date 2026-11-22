#include <string>
#include <map>

// Use VC8's string and distinguish the header's compact container layouts
// from the VC8 tree instantiated below.
#define STDWSTRING_H
#define map InputModeGroupMap
#define _Tree InputModeGroupTree
#include "InputModeGroup.h"
#undef _Tree
#undef map
#undef STDWSTRING_H

// FUNCTION: 0x0088FE90 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,InputModeGroup>>::_Buynode
typedef std::_Tree<std::_Tmap_traits<std::wstring, InputModeGroup,
    std::less<std::wstring>,
    std::allocator<std::pair<const std::wstring, InputModeGroup> >, false> > InputModeGroupTree;
template InputModeGroupTree::_Nodeptr InputModeGroupTree::_Buynode(InputModeGroupTree::_Nodeptr, InputModeGroupTree::_Nodeptr, InputModeGroupTree::_Nodeptr, const InputModeGroupTree::value_type&, char);

