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

namespace Physics { struct Contact { int d[8];   bool operator==(const Contact& o) const { return d[0] == o.d[0]; } bool operator<(const Contact& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x00575710 std::vector<Physics::Contact>::_Ucopy
template class std::vector<Physics::Contact >;
