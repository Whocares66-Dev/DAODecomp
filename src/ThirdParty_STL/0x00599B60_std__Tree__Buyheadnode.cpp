#include <map>
#include <string>
struct Value { int data[3]; bool operator<(const Value& x) const { return data[0] < x.data[0]; } bool operator==(const Value& x) const { return data[0] == x.data[0]; } };
// FUNCTION: 0x00599B60 std::_Tree::_Buynode
template class std::map<std::wstring, Value>;
