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

struct Elem112 { int d[28];   bool operator==(const Elem112& o) const { return d[0] == o.d[0]; } bool operator<(const Elem112& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x0056A0A0 std::list<Elem112>::_Incsize
template class std::list<Elem112 >;
