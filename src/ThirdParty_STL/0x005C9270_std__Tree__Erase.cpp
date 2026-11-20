#pragma inline_depth(6)
#include <map>
#include <string>
struct Key { int a, b, c, d, e, f, g; bool operator<(const Key& other) const; };
struct Value { std::wstring text; };
// FUNCTION: 0x005C9270 std::_Tree::_Erase
template class std::map<Key, Value>;

