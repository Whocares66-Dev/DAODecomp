#include <map>
struct Value { int x[4]; };
typedef std::map<unsigned int, Value>::const_iterator Iter;
// FUNCTION: 0x004FE970 std::_Tree::const_iterator::_Dec
void (Iter::*p)() = &Iter::_Dec;
