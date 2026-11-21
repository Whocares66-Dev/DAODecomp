#include <map>
#include <string>
class InputModeGroup { char data[0x88]; };
typedef std::map<std::wstring, InputModeGroup>::const_iterator Iter;
// FUNCTION: 0x0088E820 std::_Tree::const_iterator::_Dec
void (Iter::*p)() = &Iter::_Dec;
