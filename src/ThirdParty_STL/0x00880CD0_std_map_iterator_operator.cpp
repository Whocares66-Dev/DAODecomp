#include <map>
class InputMapper { public: struct KeyRecord { char data[40]; }; };
typedef std::map<int, InputMapper::KeyRecord>::const_iterator Iter;
// FUNCTION: 0x00880CD0 std::_Tree::const_iterator::_Dec
void (Iter::*p)() = &Iter::_Dec;
