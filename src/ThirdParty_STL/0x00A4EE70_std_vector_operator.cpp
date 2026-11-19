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

namespace Pathfinding { namespace MapAbstractionBuilder { struct EdgeRecord { int d[4];   bool operator==(const EdgeRecord& o) const { return d[0] == o.d[0]; } bool operator<(const EdgeRecord& o) const { return d[0] < o.d[0]; } };  } }
// FUNCTION: 0x00A4EE70 std::vector<Pathfinding::MapAbstractionBuilder::EdgeRecord>::operator=
template class std::vector<Pathfinding::MapAbstractionBuilder::EdgeRecord >;
