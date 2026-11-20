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
// FUNCTION: 0x004C6700 std::list<Elem48>::_Incsize
template class std::list<Elem48 >;
