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

struct Elem48 { int d[12];   bool operator==(const Elem48& o) const { return d[0] == o.d[0]; } bool operator<(const Elem48& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x0054B1C0 std::vector<Elem48>::resize
template class std::vector<Elem48 >;
