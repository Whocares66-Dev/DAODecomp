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

struct OnlineRec24 { int d[2];   bool operator==(const OnlineRec24& o) const { return d[0] == o.d[0]; } bool operator<(const OnlineRec24& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00480F40 std::vector<OnlineRec24>::_Ucopy
template class std::vector<OnlineRec24 >;
