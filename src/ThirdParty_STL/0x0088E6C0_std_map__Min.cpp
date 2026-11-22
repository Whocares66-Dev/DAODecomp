#include <map>
#include <string>

// Keep the verified layout declarations distinct from the VC8 templates.
#define STDWSTRING_H
#define map InputModeGroupMap
#define _Tree InputModeGroupTree
#include "InputModeGroup.h"
#undef _Tree
#undef map
#undef STDWSTRING_H

typedef std::map<std::wstring, InputModeGroup>::_Mybase GroupTree;

// FUNCTION: 0x0088E6C0 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,InputModeGroup>>::_Min
template GroupTree::_Nodeptr GroupTree::_Min(_Nodeptr);
