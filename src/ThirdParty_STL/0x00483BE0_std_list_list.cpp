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

struct OnlineRec28 { std::vector<int> v; int d[4];   bool operator==(const OnlineRec28& o) const { return d[0] == o.d[0]; } bool operator<(const OnlineRec28& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00483BE0 std::list<OnlineRec28>::~list
template class std::list<OnlineRec28 >;
