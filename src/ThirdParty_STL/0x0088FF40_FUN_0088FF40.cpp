#include <map>
#include <string>

// Keep the verified header's compact containers distinct from VC8's templates.
#define STDWSTRING_H
#define map InputModeGroupMap
#define _Tree InputModeGroupTree
#include "InputModeGroup.h"
#undef _Tree
#undef map
#undef STDWSTRING_H

// FUNCTION: 0x0088FF40 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,InputModeGroup>>::_Insert
template class std::map<std::wstring,InputModeGroup>; template class std::_Tree<std::_Tmap_traits<std::wstring,InputModeGroup,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,InputModeGroup> >,false> >;
