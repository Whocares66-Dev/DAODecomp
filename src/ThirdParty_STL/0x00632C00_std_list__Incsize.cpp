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

struct Elem16 { int d[4];   bool operator==(const Elem16& o) const { return d[0] == o.d[0]; } bool operator<(const Elem16& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00632C00 std::list<Elem16>::_Incsize
template class std::list<Elem16 >;
