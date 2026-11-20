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

struct OnlineRec68 { int d[26]; bool operator==(const OnlineRec68& o) const { return d[0] == o.d[0]; } bool operator<(const OnlineRec68& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x00492870 std::vector<OnlineRec68>::_Ufill
template class std::vector<OnlineRec68>;

