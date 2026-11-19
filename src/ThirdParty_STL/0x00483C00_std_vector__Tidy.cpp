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

struct PrereqItem { std::vector<int> v; int d[4];  ~PrereqItem() {} bool operator==(const PrereqItem& o) const { return d[0] == o.d[0]; } bool operator<(const PrereqItem& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00483C00 std::vector<PrereqItem>::_Tidy
template class std::vector<PrereqItem >;
