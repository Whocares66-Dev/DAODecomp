#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

struct Elem72 { int d[18];   bool operator==(const Elem72& o) const { return d[0] == o.d[0]; } bool operator<(const Elem72& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00576100 std::vector<Elem72>::_Buy
template class std::vector<Elem72 >;
