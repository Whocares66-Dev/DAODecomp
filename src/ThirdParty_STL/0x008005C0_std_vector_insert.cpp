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

struct Elem80 { int d[20];   bool operator==(const Elem80& o) const { return d[0] == o.d[0]; } bool operator<(const Elem80& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x008005C0 std::vector<Elem80>::insert
template class std::vector<Elem80 >;
