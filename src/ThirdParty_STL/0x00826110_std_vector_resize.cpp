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

struct Elem12A { int d[3];   bool operator==(const Elem12A& o) const { return d[0] == o.d[0]; } bool operator<(const Elem12A& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00826110 std::vector<Elem12A>::resize
template class std::vector<Elem12A >;
