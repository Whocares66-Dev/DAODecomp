#include <map>
#include <string>

// Keep the verified header's reconstructed containers distinct from VC8 STL.
#define std InputModeGroupHeaderStd
#include "InputModeGroup.h"
#undef std

template class std::map<std::wstring, InputModeGroup>;
// FUNCTION: 0x0088E6E0 std::_Tree::const_iterator::_Inc
