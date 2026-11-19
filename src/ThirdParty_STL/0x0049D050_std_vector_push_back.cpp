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

struct PrereqItem { int d[16];   bool operator==(const PrereqItem& o) const { return d[0] == o.d[0]; } bool operator<(const PrereqItem& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x0049D050 std::vector<PrereqItem>::push_back
template class std::vector<PrereqItem >;
