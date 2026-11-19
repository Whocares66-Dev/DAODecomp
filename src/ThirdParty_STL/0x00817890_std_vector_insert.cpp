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

namespace Animation { namespace AnimationTreeBuilder { struct Node { int d[19];   bool operator==(const Node& o) const { return d[0] == o.d[0]; } bool operator<(const Node& o) const { return d[0] < o.d[0]; } };  } }
// FUNCTION: 0x00817890 std::vector<Animation::AnimationTreeBuilder::Node>::insert
template class std::vector<Animation::AnimationTreeBuilder::Node >;
