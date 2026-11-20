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

namespace Graphics { struct MaterialStateEntry { int d[20];   bool operator==(const MaterialStateEntry& o) const { return d[0] == o.d[0]; } bool operator<(const MaterialStateEntry& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x0067A390 std::vector<?>::size
template class std::vector<Graphics::MaterialStateEntry >;

