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

struct PrereqItem { int d[4];   bool operator==(const PrereqItem& o) const { return d[0] == o.d[0]; } bool operator<(const PrereqItem& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x0087EAD0 std::vector<PrereqItem>::insert
template class std::vector<PrereqItem >;

