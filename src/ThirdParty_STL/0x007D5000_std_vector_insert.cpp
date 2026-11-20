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

struct Elem68 { int d[17];   bool operator==(const Elem68& o) const { return d[0] == o.d[0]; } bool operator<(const Elem68& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x007D5000 std::vector<Elem68>::insert
template class std::vector<Elem68 >;
