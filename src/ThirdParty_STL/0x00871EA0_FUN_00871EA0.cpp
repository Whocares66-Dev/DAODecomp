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

struct OnlineRec40A { std::vector<int> v; int d[1];  ~OnlineRec40A() {} bool operator==(const OnlineRec40A& o) const { return d[0] == o.d[0]; } bool operator<(const OnlineRec40A& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00871EA0 std::vector<OnlineRec40A>::_Destroy
template class std::vector<OnlineRec40A >;
