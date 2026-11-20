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

struct Elem44 { int d[11];   bool operator==(const Elem44& o) const { return d[0] == o.d[0]; } bool operator<(const Elem44& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x0054A3F0 std::list<Elem44>::_Incsize
template class std::list<Elem44 >;

