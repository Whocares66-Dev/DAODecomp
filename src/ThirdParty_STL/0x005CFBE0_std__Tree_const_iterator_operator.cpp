#include <map>
#include <string>
typedef std::map<std::wstring, std::wstring>::const_iterator Iter;
// FUNCTION: 0x005CFBE0 std::_Tree::const_iterator::_Dec
void (Iter::*p)() = &Iter::_Dec;
