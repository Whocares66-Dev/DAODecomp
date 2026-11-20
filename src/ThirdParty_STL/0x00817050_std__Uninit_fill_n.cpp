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

namespace Animation { namespace AnimationTreeBuilder { struct Node { unsigned d[19]; Node& operator=(const Node& o) { for (int i=0;i<19;++i) d[i]=o.d[i]; return *this; } bool operator==(const Node& o) const { return d[0] == o.d[0]; } bool operator<(const Node& o) const { return d[0] < o.d[0]; } }; } }
// FUNCTION: 0x00817050 std::vector<Animation::AnimationTreeBuilder::Node>::_Ufill
template class std::vector<Animation::AnimationTreeBuilder::Node>;

