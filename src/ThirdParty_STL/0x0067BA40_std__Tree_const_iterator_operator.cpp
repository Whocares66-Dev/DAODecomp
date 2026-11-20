#include <map>
struct Value { int x[5]; };
typedef std::map<int, Value>::const_iterator Iter;
// FUNCTION: 0x0067BA40 std::_Tree::const_iterator::_Dec
void (Iter::*p)() = &Iter::_Dec;
