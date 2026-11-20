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

struct OnlineRec24 { int d[9]; bool operator==(const OnlineRec24& o) const { return d[0] == o.d[0]; } bool operator<(const OnlineRec24& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x00480E10 std::vector<OnlineRec24>::_Ufill
template class std::vector<OnlineRec24>;
