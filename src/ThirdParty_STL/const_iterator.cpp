#include "../../include/std/_Tree/const_iterator.h"

// From src/ThirdParty_STL/0x0045F110_std__Tree_const_iterator__Inc.cpp
// Instantiation emits the original SDK _Inc body from <xtree>.
// FUNCTION: 0x0045F110 std::_Tree::const_iterator::_Inc
template class std::multimap<std::wstring, void*>;

// Resolve the hierarchy's argument-free spelling in trailing type queries.
// This alias is local to the implementation so SDK headers keep their
// ordinary template spelling. The queried iterator is the SDK type above.
#define _Tree multimap<std::wstring, void*>::_Mybase
