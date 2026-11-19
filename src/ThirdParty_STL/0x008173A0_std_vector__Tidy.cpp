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

namespace Animation { namespace AnimationTreeBuilder { struct Node { std::vector<int> v; int d[16];  ~Node() {} bool operator==(const Node& o) const { return d[0] == o.d[0]; } bool operator<(const Node& o) const { return d[0] < o.d[0]; } };  } }
// FUNCTION: 0x008173A0 std::vector<Animation::AnimationTreeBuilder::Node>::_Tidy
template class std::vector<Animation::AnimationTreeBuilder::Node >;
