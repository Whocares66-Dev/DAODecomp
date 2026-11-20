#include <map>
struct K { unsigned low, high; bool operator<(const K& o) const { return high < o.high || (high == o.high && low < o.low); } };
struct V { int a,b,c,d; };
// FUNCTION: 0x0067BA00 std::_Tree::_Lbound
template class std::map<K, V>;
