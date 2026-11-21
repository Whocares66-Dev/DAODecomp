#include <map>
struct Value { int x[7]; };
typedef std::map<int, Value>::const_iterator Iter;
// FUNCTION: 0x004E6E50 std::_Tree::const_iterator::_Dec
void (Iter::*p)() = &Iter::_Dec;
