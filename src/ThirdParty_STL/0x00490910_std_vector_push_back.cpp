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

struct OnlineRec40A { int d[16];   bool operator==(const OnlineRec40A& o) const { return d[0] == o.d[0]; } bool operator<(const OnlineRec40A& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00490910 std::vector<OnlineRec40A>::push_back
template class std::vector<OnlineRec40A >;
