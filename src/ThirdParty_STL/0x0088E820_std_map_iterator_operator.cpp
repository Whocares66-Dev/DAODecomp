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

typedef std::map<std::wstring, InputModeGroup>::const_iterator GroupIterator;
// FUNCTION: 0x0088E820 std::_Tree::const_iterator::_Dec
void (GroupIterator::*p)() = &GroupIterator::_Dec;
