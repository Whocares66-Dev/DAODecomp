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

struct Elem20 { int d[5];   bool operator==(const Elem20& o) const { return d[0] == o.d[0]; } bool operator<(const Elem20& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x0054CB20 std::vector<Elem20>::resize
template class std::vector<Elem20 >;
