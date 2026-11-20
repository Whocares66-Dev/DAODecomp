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

struct Elem84 { int d[21];   bool operator==(const Elem84& o) const { return d[0] == o.d[0]; } bool operator<(const Elem84& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x007B55A0 std::vector<Elem84>::_Buy
template class std::vector<Elem84 >;
