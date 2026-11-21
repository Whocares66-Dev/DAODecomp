#include <map>
struct Value { int x[2]; };
typedef std::map<int, Value>::const_iterator Iter;
// FUNCTION: 0x004F2620 std::_Tree::const_iterator::_Dec
void (Iter::*p)() = &Iter::_Dec;
