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

struct Elem6 { short d[3]; bool operator==(const Elem6& o) const { return d[0] == o.d[0]; } bool operator<(const Elem6& o) const { return d[0] < o.d[0]; } };

// FUNCTION: 0x0053DCF0 std::vector<Elem6>::size
template class std::vector<Elem6>;
