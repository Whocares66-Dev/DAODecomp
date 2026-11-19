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

struct Elem20 { int d[5];   bool operator==(const Elem20& o) const { return d[0] == o.d[0]; } bool operator<(const Elem20& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x0052BA90 std::vector<Elem20>::push_back
template class std::vector<Elem20 >;
