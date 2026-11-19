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

struct OnlineRec84 { int d[33];   bool operator==(const OnlineRec84& o) const { return d[0] == o.d[0]; } bool operator<(const OnlineRec84& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x004841D0 std::vector<OnlineRec84>::insert
template class std::vector<OnlineRec84 >;
