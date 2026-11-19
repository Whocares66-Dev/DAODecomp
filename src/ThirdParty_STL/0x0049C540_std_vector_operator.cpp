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

struct PrereqItem { std::wstring w; int d[9];  ~PrereqItem() {} bool operator==(const PrereqItem& o) const { return d[0] == o.d[0]; } bool operator<(const PrereqItem& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x0049C540 std::vector<PrereqItem>::operator=
template class std::vector<PrereqItem >;
