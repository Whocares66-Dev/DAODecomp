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

struct NxSweepQueryHit { int d[4];   bool operator==(const NxSweepQueryHit& o) const { return d[0] == o.d[0]; } bool operator<(const NxSweepQueryHit& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00823270 std::vector<NxSweepQueryHit>::_Ucopy
template class std::vector<NxSweepQueryHit >;
