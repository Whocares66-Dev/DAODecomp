#pragma inline_depth(6)
#include <set>
#include <string>
struct Value { std::wstring text; int padding[3]; bool operator<(const Value& other) const; ~Value(); };
// FUNCTION: 0x00574C70 std::_Tree::_Erase
template class std::set<Value>;