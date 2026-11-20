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

namespace Graphics { struct MaterialStateEntry { int d[17];   bool operator==(const MaterialStateEntry& o) const { return d[0] == o.d[0]; } bool operator<(const MaterialStateEntry& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x004FA060 std::vector<Graphics::MaterialStateEntry>::size
template class std::vector<Graphics::MaterialStateEntry >;
