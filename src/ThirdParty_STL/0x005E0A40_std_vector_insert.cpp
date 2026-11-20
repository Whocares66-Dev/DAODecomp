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
// FUNCTION: 0x005E0A40 std::vector<Elem40>::insert
template class std::vector<Elem40 >;
