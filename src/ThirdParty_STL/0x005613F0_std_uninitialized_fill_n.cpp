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

struct Elem36 { int d[9]; bool operator==(const Elem36& o) const { return d[0] == o.d[0]; } bool operator<(const Elem36& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x005613F0 std::vector<Elem36>::_Ufill
template class std::vector<Elem36>;
