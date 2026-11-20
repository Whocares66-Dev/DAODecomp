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

struct Elem40 { int d[10];   bool operator==(const Elem40& o) const { return d[0] == o.d[0]; } bool operator<(const Elem40& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x0060FE00 std::list<Elem40>::_Incsize
template class std::list<Elem40 >;
