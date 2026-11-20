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

struct AbilityHeader { int d[4]; bool operator==(const AbilityHeader& o) const { return d[0] == o.d[0]; } bool operator<(const AbilityHeader& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x005E6060 std::vector<AbilityHeader>::_Ufill
 template class std::vector<AbilityHeader>;
