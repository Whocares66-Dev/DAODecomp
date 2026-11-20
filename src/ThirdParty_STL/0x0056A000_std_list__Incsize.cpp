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

struct Elem108 { int d[27];   bool operator==(const Elem108& o) const { return d[0] == o.d[0]; } bool operator<(const Elem108& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x0056A000 std::list<Elem108>::_Incsize
template class std::list<Elem108 >;
