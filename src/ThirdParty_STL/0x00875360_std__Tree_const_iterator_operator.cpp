#include <map>
struct Value { int x[3]; };
typedef std::map<int, Value>::const_iterator Iter;
// FUNCTION: 0x00875360 std::_Tree::const_iterator::_Dec
void (Iter::*p)() = &Iter::_Dec;
