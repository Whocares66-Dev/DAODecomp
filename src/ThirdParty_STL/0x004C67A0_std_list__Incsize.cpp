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

struct Elem28 { int d[7];   bool operator==(const Elem28& o) const { return d[0] == o.d[0]; } bool operator<(const Elem28& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x004C67A0 std::list<Elem28>::_Incsize
template class std::list<Elem28 >;
