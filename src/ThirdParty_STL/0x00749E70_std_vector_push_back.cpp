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

struct TintBlock { int d[47];   bool operator==(const TintBlock& o) const { return d[0] == o.d[0]; } bool operator<(const TintBlock& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00749E70 std::vector<TintBlock>::push_back
template class std::vector<TintBlock >;
