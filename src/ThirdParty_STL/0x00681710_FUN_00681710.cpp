#pragma inline_depth(6)
#include <map>
#include <vector>
struct Value { int padding; std::vector<void*> items; };
// FUNCTION: 0x00681710 std::_Tree::_Erase
template class std::map<int, Value>;
