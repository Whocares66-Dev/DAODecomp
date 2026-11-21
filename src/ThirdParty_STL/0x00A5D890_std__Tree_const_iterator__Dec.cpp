#include <map>
struct Value { int x[1]; };
typedef std::map<int, Value>::const_iterator Iter;
// FUNCTION: 0x00A5D890 std::_Tree::const_iterator::_Dec
void (Iter::*p)() = &Iter::_Dec;
