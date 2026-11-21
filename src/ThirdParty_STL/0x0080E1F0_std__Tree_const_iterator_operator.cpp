#include <map>
#include <string>
struct RefHandle { int value[2]; };
typedef std::map<std::wstring, RefHandle>::const_iterator Iter;
// FUNCTION: 0x0080E1F0 std::_Tree::const_iterator::_Dec
void (Iter::*p)() = &Iter::_Dec;
