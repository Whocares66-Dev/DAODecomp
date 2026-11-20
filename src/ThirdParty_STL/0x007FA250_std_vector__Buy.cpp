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

struct Elem136 { int d[34];   bool operator==(const Elem136& o) const { return d[0] == o.d[0]; } bool operator<(const Elem136& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x007FA250 std::vector<Elem136>::_Buy
template class std::vector<Elem136 >;
