#pragma inline_depth(6)
#include <map>
#include <list>
namespace InputMapper { struct Entry; enum KeyWord { }; }
struct Value { int padding; std::list<InputMapper::Entry*> items; int tail; };
// FUNCTION: 0x0087C800 std::_Tree::_Erase
template class std::map<int, Value>;
