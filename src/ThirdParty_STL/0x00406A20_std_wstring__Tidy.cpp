#pragma inline_depth(6)
#include <map>
#include <string>
struct Key { int a, b, c; bool operator<(const Key& other) const; };
struct Value { std::wstring text; int padding; };
// FUNCTION: 0x00406A20 std::_Tree::_Erase
template class std::map<Key, Value>;
