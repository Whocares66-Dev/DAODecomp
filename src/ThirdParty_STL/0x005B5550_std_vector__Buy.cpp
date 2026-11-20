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

namespace GraphicsStructures { struct ModelNodeRecord { int d[14];   bool operator==(const ModelNodeRecord& o) const { return d[0] == o.d[0]; } bool operator<(const ModelNodeRecord& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x005B5550 std::vector<GraphicsStructures::ModelNodeRecord>::_Buy
template class std::vector<GraphicsStructures::ModelNodeRecord >;
