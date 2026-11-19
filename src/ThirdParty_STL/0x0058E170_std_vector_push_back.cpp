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

namespace GraphicsStructures { struct ClothAttachment { int d[14];   bool operator==(const ClothAttachment& o) const { return d[0] == o.d[0]; } bool operator<(const ClothAttachment& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x0058E170 std::vector<GraphicsStructures::ClothAttachment>::push_back
template class std::vector<GraphicsStructures::ClothAttachment >;
